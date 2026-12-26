#!/usr/bin/env python3
"""Check that the `#ifdef NON_MATCHING` C does the same as the original assembly it stands in for.
  check_nonmatching.py [CASES]    random cases for each function, default 1500
Compiles that C, then runs it and the original code from disc/TEKKEN.EXE in a small R3000 interpreter, from the same memory.
Every byte they write outside the stack has to be the same. Run build.py first.
"""
import os, random, re, struct, subprocess, sys
from concurrent.futures import ProcessPoolExecutor
sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
import build
os.chdir(build.ROOT)

SRC, OUT, AT = 'src/code_8004B334.c', 'build/nonmatching', 0x80300000
STACK, RET = 0x801FFF00, 0xDEAD0000
s32 = lambda v: (v & 0xFFFFFFFF ^ 0x80000000) - 0x80000000
s16 = lambda v: (v & 0xFFFF ^ 0x8000) - 0x8000

def compile_c():
    """-> {name: address}, linked at AT against the matching build"""
    open(OUT + '.c', 'w').write(f'#define NON_MATCHING\n#include "{build.ROOT}/{SRC}"\n')
    build.compile_c(OUT + '.c', OUT + '.o')
    build.run([build.MIPS + 'ld', '-EL', '-nostdlib', '--no-check-sections', '--allow-multiple-definition', '-Ttext', hex(AT | 0xFFFFFFFF << 32), '-e', '0', '-o', OUT + '.elf', OUT + '.o', '-R', 'build/tekken.elf'])
    build.run([build.MIPS + 'objcopy', '-O', 'binary', '-j', '.text', OUT + '.elf', OUT + '.bin'])
    return symbols(OUT + '.elf')

def symbols(elf):
    out = subprocess.run([build.MIPS + 'nm', elf], capture_output=True, text=True).stdout
    return {n: int(a, 16) for a, n in re.findall(r'^(\w+) \w (\w+)$', out, re.M)}

class Machine:
    def __init__(self, parts):
        self.base, self.mem, self.written = parts, {}, set()

    def byte(self, a):
        if a in self.mem: return self.mem[a]
        for start, data in self.base:
            if start <= a < start + len(data): return data[a - start]
        raise Exception(f'read of unset memory {a:08X}')

    def load(self, a, n):
        if a % n: raise Exception(f'unaligned read {a:08X}')
        return int.from_bytes(bytes(self.byte(a + i) for i in range(n)), 'little')

    def store(self, a, v, n):
        if a % n: raise Exception(f'unaligned write {a:08X}')
        for i in range(n):
            self.mem[a + i] = v >> 8 * i & 255
            self.written.add(a + i)

    def put(self, a, fmt, *v):
        for i, b in enumerate(struct.pack('<' + fmt, *v)): self.mem[a + i] = b

    def gte(self, op, c):
        if op & 0x3F == 0x30:                       # RTPT, simplified division: both versions leave this to the chip
            for i in range(3):
                xy, z = c[2 * i], s16(c[2 * i + 1])
                x, y = s16(xy), s16(xy >> 16)
                r = [(sum(m * v for m, v in zip(self.rot[k], (x, y, z))) >> 12) + self.trans[k] for k in range(3)]
                depth = max(1, min(0xFFFF, r[2]))
                p = [max(-0x400, min(0x3FF, r[k] * 512 // depth)) & 0xFFFF for k in (0, 1)]
                c[16 + i], c[17 + i] = c[17 + i], depth
                c[12 + i] = p[1] << 16 | p[0]
        elif op & 0x3F == 0x06:                     # NCLIP
            x, y = [s16(c[i]) for i in (12, 13, 14)], [s16(c[i] >> 16) for i in (12, 13, 14)]
            c[24] = (x[0] * y[1] + x[1] * y[2] + x[2] * y[0] - x[0] * y[2] - x[1] * y[0] - x[2] * y[1]) & 0xFFFFFFFF
        elif op & 0x3F == 0x3D:                     # GPF, shifted by 12
            for i in (9, 10, 11): c[i] = max(-0x8000, min(0x7FFF, s16(c[8]) * s16(c[i]) >> 12)) & 0xFFFFFFFF
        else: raise Exception(f'coprocessor command {op:08X}')

    def call(self, pc, *args):
        r = [0xBAD00000 + 4 * i for i in range(32)]     # what a register holds that nobody set
        r[0], r[29], r[31] = 0, STACK, RET
        r[4:4 + len(args)] = [a & 0xFFFFFFFF for a in args]
        saved = r[16:24] + r[28:31]
        c, lo, hi, loading, target, steps = [0] * 32, 0, 0, 0, None, 0
        while pc != RET:
            steps += 1
            if steps > 200000: raise Exception('does not end')
            w = self.load(pc, 4)
            op, rs, rt, rd, sh, fn = w >> 26, w >> 21 & 31, w >> 16 & 31, w >> 11 & 31, w >> 6 & 31, w & 63
            imm, a, b = s16(w), r[rs], r[rt]
            # a loaded register is not there yet for the next instruction
            reads = {rs, rt} if op in (0, 4, 5) or op >= 40 and op != 58 else {rt} if op == 18 and rs == 4 else {rs} if op != 18 else set()
            if loading and loading in reads: raise Exception(f'{pc:08X} uses a register that is still loading')
            loading, jump, v, to = 0, None, None, rt
            if op == 0:
                to = rd
                if fn == 0: v = b << sh
                elif fn == 2: v = b >> sh
                elif fn == 3: v = s32(b) >> sh
                elif fn == 8: jump, to = a, 0
                elif fn == 9: jump, v = a, pc + 8
                elif fn == 0x10: v = hi
                elif fn == 0x12: v = lo
                elif fn in (0x18, 0x19):
                    m = s32(a) * s32(b) if fn == 0x18 else a * b
                    lo, hi, to = m & 0xFFFFFFFF, m >> 32 & 0xFFFFFFFF, 0
                elif fn in (0x20, 0x21): v = a + b
                elif fn in (0x22, 0x23): v = a - b
                elif fn == 0x24: v = a & b
                elif fn == 0x25: v = a | b
                elif fn == 0x26: v = a ^ b
                elif fn == 0x2A: v = s32(a) < s32(b)
                elif fn == 0x2B: v = a < b
                else: raise Exception(f'{pc:08X}: {w:08X}')
            elif op == 1:
                if (s32(a) < 0) != bool(rt & 1): jump = pc + 4 + imm * 4
            elif op in (2, 3):
                jump = pc & 0xF0000000 | (w & 0x3FFFFFF) << 2
                if op == 3: v, to = pc + 8, 31
            elif op in (4, 5):
                if (a == b) == (op == 4): jump = pc + 4 + imm * 4
            elif op in (6, 7):
                if (s32(a) <= 0) == (op == 6): jump = pc + 4 + imm * 4
            elif op in (8, 9): v = a + imm
            elif op == 10: v = s32(a) < imm
            elif op == 11: v = a < (imm & 0xFFFFFFFF)
            elif op == 12: v = a & w & 0xFFFF
            elif op == 13: v = a | w & 0xFFFF
            elif op == 14: v = a ^ w & 0xFFFF
            elif op == 15: v = w << 16
            elif op == 18:
                if w >> 25 & 1: self.gte(w, c)
                elif rs == 0: v, loading = c[rd], rt
                elif rs == 4: c[rd] = b
                else: raise Exception(f'{pc:08X}: {w:08X}')
            elif op in (32, 33, 35, 36, 37):
                n = {0: 1, 1: 2, 3: 4}[op & 3]
                v, loading = self.load(a + imm & 0xFFFFFFFF, n), rt
                if op == 32: v = (v ^ 0x80) - 0x80
                if op == 33: v = s16(v)
            elif op in (40, 41, 43): self.store(a + imm & 0xFFFFFFFF, b, {40: 1, 41: 2, 43: 4}[op])
            elif op == 50: c[rt] = self.load(a + imm & 0xFFFFFFFF, 4)
            elif op == 58: self.store(a + imm & 0xFFFFFFFF, c[rt], 4)
            else: raise Exception(f'{pc:08X}: {w:08X}')
            if v is not None and to: r[to] = v & 0xFFFFFFFF
            pc, target = (target if target is not None else pc + 4), jump
        if saved != r[16:24] + r[28:31]: raise Exception('changed a saved register')
        return {a: self.mem[a] for a in self.written if not STACK - 0x1000 <= a < STACK + 0x40}

def part_case(rng, m, sym):
    """A fighter part in memory -> arguments, how many faces it has"""
    n = rng.choice([-1, 0, 1, 3, 4, 170, rng.randrange(3, 60), rng.randrange(3, 60)])
    tri, quad = rng.choice([0, 1, rng.randrange(30)]), rng.choice([0, 1, rng.randrange(30)])
    part, tmd, verts, faces, draw, ot = 0x80200000, 0x80200100, 0x80201000, 0x80203000, 0x80200200, 0x80204000
    packets = [0x80210000, 0x80212000, 0x80214000, 0x80216000]
    m.rot = [[rng.randrange(-4096, 4097) for _ in range(3)] for _ in range(3)]
    m.trans = [rng.randrange(-300, 300), rng.randrange(-300, 300), rng.randrange(0, 9000)]
    size = rng.choice([2, 40, 500, 32767])
    m.put(part, 'iIIii6I', 0, 0, tmd, 0, 0, *packets, 0, 0)
    m.put(tmd, '5I', verts, 0, 0, 0, faces)
    m.put(verts, 'i', n)
    for i in range(max(n, 0) + 3): m.put(verts + 4 + 8 * i, '4h', *(rng.randint(-size, size) for _ in range(3)), 0)
    for i in range(256): m.put(0x1F800000 + 4 * i, 'I', rng.getrandbits(32))      # left there by earlier code
    pick = lambda: rng.randrange(max(n, 1))
    m.put(faces, 'I', tri)
    for i in range(tri): m.put(faces + 4 + 4 * i, '4B', pick(), pick(), pick(), rng.randrange(256))
    at = faces + 4 + 4 * tri
    m.put(at, 'I', quad)
    for i in range(quad): m.put(at + 4 + 4 * i, '4B', *(pick() for _ in range(4)))
    m.put(draw, '2I', 0, ot)
    for i in range(1024): m.put(ot + 4 * i, 'I', rng.getrandbits(32))
    for p in packets:
        for i in range(0, 0x500, 4): m.put(p + i, 'I', rng.getrandbits(32))
    m.put(sym['gActiveBuffer'], 'i', rng.randrange(2))
    return (part, draw, rng.randrange(2)), tri + quad if n > 0 else 0

def matrix_case(rng, m, sym):
    angle = lambda: rng.choice([0, 0x4000, -0x8000, -0x4000, -1, 15, 16, 0x7FFF] + [rng.randrange(-0x8000, 0x8000)] * 16)
    m.put(0x80200000, '4h', angle(), angle(), angle(), rng.randrange(-0x8000, 0x8000))
    return (0x80200000, 0x80200100), 1

CASES = {'DrawFighterPart': part_case, 'MakeJointMatrix': matrix_case}

def check(job):
    name, seeds, new, sym = job
    exe, code = open(build.EXE, 'rb').read()[0x800:], open(OUT + '.bin', 'rb').read()
    faces = drawn = 0
    for seed in seeds:
        got = []
        for at in (sym[name], new[name]):
            m = Machine([(build.BASE, exe), (AT, code)])
            args, count = CASES[name](random.Random(seed), m, sym)
            try: got.append(m.call(at, *args))
            except Exception as e: return f'{name}, case {seed}, {"C" if got else "original"}: {e}'
        if got[0] != got[1]:
            bad = sorted(a for a in got[0].keys() | got[1].keys() if got[0].get(a) != got[1].get(a))
            return f'{name}, case {seed}: {len(bad)} bytes differ, first at {bad[0]:08X}'
        faces += count
        drawn += sum(0x80210000 <= a < 0x80218000 and a & 3 == 0 and (a & 0x1FFF) % (0x28 if a & 0x4000 else 0x20) == 0 for a in got[0])
    return name, len(seeds), faces, drawn

def main():
    n = int(sys.argv[1]) if len(sys.argv) > 1 else 1500
    new, sym = compile_c(), symbols('build/tekken.elf')
    jobs = [(f, range(n)[i::8], new, sym) for f in CASES for i in range(8)]
    with ProcessPoolExecutor(8) as pool: results = list(pool.map(check, jobs))
    bad = [r for r in results if isinstance(r, str)]
    if bad: sys.exit('DIFFERENT\n' + '\n'.join(bad))
    for f in CASES:
        c, faces, drawn = (sum(r[k] for r in results if r[0] == f) for k in (1, 2, 3))
        print(f'SAME  {f}: {c} cases' + (f', {drawn} of {faces} faces drawn' if drawn else ''))

if __name__ == '__main__': main()
