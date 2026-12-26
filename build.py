#!/usr/bin/env python3
"""Split disc/TEKKEN.EXE, compile src/, link, and compare with the original.
With `GALAGA=1` in the environment, or `galaga` as an argument: the same for the boot program, in galaga/.
  build.py            incremental build + SHA-1 check
  build.py --split    re-run splat first (after editing tekken.yaml or symbol_addrs.txt)
"""
import glob, hashlib, os, re, shutil, struct, subprocess, sys
from concurrent.futures import ProcessPoolExecutor, ThreadPoolExecutor
ROOT = os.path.dirname(os.path.abspath(__file__))
if 'galaga' in sys.argv or os.environ.get('GALAGA'):
    os.environ['GALAGA'] = '1'       # worker processes import this file again
    ROOT += '/galaga'
    NAME, BASE, EXE, OUT = 'galaga', 0x80150000, '../disc/SLUS_000.06', 'build/SLUS_000.06'
    MIPS_CC = {'src/boot.c': 0x801AD58C}
else:
    NAME, BASE, EXE, OUT = 'tekken', 0x80010000, 'disc/TEKKEN.EXE', 'build/TEKKEN.EXE'
    MIPS_CC = {'src/boot.c': 0x800A1834}
# MIPS_CC: files built with Sony's MIPS C 2.11 instead of GCC, and the address of their data
T = os.environ.get('PSX_TOOLCHAIN', os.path.expanduser('~/psx-decomp'))
GCC = os.environ.get('PSX_GCC', '2.5.7')
CFLAGS = '-O2 -G0 -mips1 -mgas -msoft-float -quiet'.split()
MIPS = T + '/bin/mips-linux-gnu-'
AS = [MIPS + 'as', '-EL', '-march=r3000', '-mtune=r3000', '-mabi=32', '-G0', '-no-pad-sections', '-Iinclude', '-I.']
INCLUDE = 'include'

def run(cmd, data=None):
    r = subprocess.run(cmd, input=data, capture_output=True)
    if r.returncode or b'rror:' in r.stderr:
        err = [l for l in r.stderr.decode(errors='replace').splitlines() if 'warning:' not in l]
        sys.exit('\n'.join([f"failed: {' '.join(cmd)}"] + err[-30:]))
    return r.stdout

_maspsx = None
def maspsx(asm):
    """maspsx --aspsx-version=2.21 -G0 --expand-div, without starting a Python for every file"""
    global _maspsx
    if not _maspsx:
        sys.path.append(T + '/maspsx')
        import importlib.util
        spec = importlib.util.spec_from_file_location('maspsx_cli', T + '/maspsx/maspsx.py')
        cli = importlib.util.module_from_spec(spec); spec.loader.exec_module(cli)
        c = cli.config_for_aspsx_version('2.21')
        keep = ('expand_li', 'li_small_uses_addiu', 'nop_at_expansion', 'nop_mflo_mfhi', 'nop_lw_lw', 'sltu_at', 'addiu_at', 'div_uses_tge',
                'gp_allow_offset', 'gp_allow_la', 'gp_allow', 'lcomm_alignment', 'comm_uses_sdata_limit')
        _maspsx = lambda lines: cli.MaspsxProcessor(lines, sdata_limit=0, expand_div=True, use_comm_section=False, use_comm_for_lcomm=False,
                                                    max_comm_alignment=16, **{k: getattr(c, k) for k in keep}).process_lines()
    return ('\n'.join(_maspsx(asm.decode().splitlines(True))) + '\n').encode()

def compile_c(src, obj, gcc=GCC, cflags=CFLAGS):
    g = f'{T}/gcc/{gcc}/'
    # the period cpp is 32-bit and cannot stat files on a Windows drive
    pre = run([T + '/bin/cpp', '-P', '-undef', '-D__GNUC__=2', '-Dmips', '-D__mips__', '-D_LANGUAGE_C', '-I' + INCLUDE] + ['-I../include'] * (NAME == 'galaga') + [src])
    asm = run([g + 'cc1'] + cflags, pre)
    run(AS + ['-o', obj, '-'], maspsx(asm))

def compile_mips(src, obj):
    """MIPS C 2.11 writes ECOFF, so turn its code and relocations into assembly for the GNU linker"""
    run([T + '/newscc/usr/bin/cc', '-c', '-EL', '-O2', '-G', '0', src, '-o', obj + '.ecoff'])
    d, exe = open(obj + '.ecoff', 'rb').read(), open(EXE, 'rb').read()
    (_, _, _, symptr, _, opt), sect = struct.unpack_from('>HHiiiH', d), {}
    for at in range(20 + opt, 20 + opt + 40 * d[3], 40):
        name, _, vaddr, size, ptr, relptr, _, nrel = struct.unpack_from('>8s6iH', d, at)
        sect[name.split(b'\0')[0]] = vaddr, d[ptr:ptr + size], relptr, nrel
    _, code, relptr, nrel = sect[b'.text']
    dstart, data, _, _ = sect[b'.data']
    # the strings are still linked from the split, so they have to be the same ones
    at = MIPS_CC[src] - BASE + 0x800
    if data.rstrip(b'\0') != exe[at:at + len(data)].rstrip(b'\0'): sys.exit(f'{src}: data differs from the original')
    names, (count, ext) = struct.unpack_from('>i', d, symptr + 68)[0], struct.unpack_from('>ii', d, symptr + 88)
    syms = []
    for i in range(count):
        iss, value, bits = struct.unpack_from('>iiI', d, ext + 16 * i + 4)
        syms.append((d[names + iss:d.index(b'\0', names + iss)].decode(), value, bits >> 21 & 31))
    words = list(struct.unpack(f'<{len(code) // 4}I', code))
    rel, hi = {}, []
    for i in range(nrel):
        at, r = struct.unpack_from('>iI', d, relptr + 8 * i)
        rt, rs, sym = words[at // 4] >> 16 & 31, words[at // 4] >> 21 & 31, syms[r >> 8] if r & 1 else None
        kind = r >> 1 & 15
        if kind == 3: rel[at] = f'jal {sym[0]}'
        elif kind == 4: hi.append((at, rt))
        elif kind == 5:
            low = (words[at // 4] & 0xFFFF ^ 0x8000) - 0x8000
            for h, reg in hi or [(None, None)]:
                off = ((words[h // 4] & 0xFFFF) << 16) + low if h is not None else low
                where = f'{sym[0]}+{off}' if sym else f'0x{MIPS_CC[src] + off - dstart:X}'
                if h is not None: rel[h] = f'lui ${reg}, %hi({where})'
            rel[at] = f'addiu ${rt}, ${rs}, %lo({where})'; hi = []
        else: sys.exit(f'{src}: relocation type {kind} at 0x{at:X}')
    labels = {v: n for n, v, storage in syms if storage == 1}
    text = ['.set noreorder', '.set noat', '.text']
    for i, w in enumerate(words):
        if i * 4 in labels: text += [f'.globl {labels[i * 4]}', f'.type {labels[i * 4]}, @function', labels[i * 4] + ':']
        text.append(rel.get(i * 4, f'.word 0x{w:08X}'))
    run(AS + ['-o', obj, '-'], ('\n'.join(text) + '\n').encode())

def build_obj(src):
    obj = f'build/{src}.o'
    deps = [src] + glob.glob('include/*') + glob.glob('../include/*') * (NAME == 'galaga')
    if src.startswith('src/'):       # INCLUDE_ASM pulls in split files
        deps += glob.glob(f'asm/nonmatchings/{src[4:-2]}/*.s')
    if os.path.exists(obj) and os.path.getmtime(obj) > max(map(os.path.getmtime, deps)): return
    os.makedirs(os.path.dirname(obj), exist_ok=True)
    if src in MIPS_CC: compile_mips(src, obj)
    elif src.endswith('.c'): compile_c(src, obj)
    else: run(AS + ['-o', obj, src])

def data_names():
    return {n: int(a, 16) for n, a in re.findall(r'^(\w+) = (0x\w+);(?!.*type:func)', open('symbol_addrs.txt').read(), re.M)}

def fix_asm():
    files = glob.glob('asm/**/*.s', recursive=True)
    with ThreadPoolExecutor() as ex:
        text = dict(zip(files, ex.map(lambda f: open(f).read(), files)))
        def fix(f):
            # 0x1770 disassembles as a MIPS II trap that the assembler refuses for the R3000
            t = re.sub(r'\btge +\$zero, \$zero, 93\b', '.word 0x1770', text[f])
            # switch targets are used by tables in another file, but '.L' labels never leave theirs
            t = re.sub(r'\.L([0-9A-F]{8})\b', lambda m: 'jtgt_' + m[1] if m[0] in targets else m[0], t)
            # data following a C string or jump table must restart on its own boundary, counted from the start of its file's data
            m = re.search(r'nonmatchings/(\w+)/(\w+)\.s$', f)
            at = m and (int(m[2][2:], 16) if m[2].startswith('D_8') else names.get(m[2], 1))
            if m and at % 4 == 0: t = f".align {2 if (at - start[m[1]]) % 8 else 3}\n" + t
            if t != text[f]: open(f, 'w').write(t)
        start = {n: int(a, 16) + BASE - 0x800 for a, n in re.findall(r'\[0x(\w+), \.rodata, (\w+)\]', open(NAME + '.yaml').read())}
        names = data_names()
        targets = {l for f in files if '/data/' in f for l in re.findall(r'\.word (\.L[0-9A-F]{8})', text[f])}
        list(ex.map(fix, files))
    p = 'include/labels.inc'
    s = open(p).read()
    t = s.replace('jlabel label, visibility=local', 'jlabel label, visibility=global')
    if s != t: open(p, 'w').write(t)

def main():
    os.chdir(ROOT)
    if '--split' in sys.argv or not os.path.exists(f'build/{NAME}.ld'):
        for d in ('asm', 'build'): shutil.rmtree(d, ignore_errors=True)
        os.makedirs('build')
        run([T + '/venv/bin/splat', 'split', NAME + '.yaml'])
        fix_asm()
    srcs = ['asm/header.s'] + glob.glob('asm/*.s') + glob.glob('asm/data/*.s') + glob.glob('src/**/*.c', recursive=True)
    with ProcessPoolExecutor() as ex: list(ex.map(build_obj, set(srcs)))
    # addresses the split has no label for: strings one C function now writes itself, or the middle of a data item
    names = {n: int(n[2:], 16) for f in glob.glob('asm/nonmatchings/*/*.s') + glob.glob('src/*.c')
             for n in re.findall(r'(?:%lo\(|^extern .*?\b)(D_80[01][0-9A-F]{5})\b', open(f).read(), re.M)} | data_names()
    open('build/strings.ld', 'w').write(''.join(f'PROVIDE({n} = 0x{a:X});\n' for n, a in sorted(names.items())))
    run([MIPS + 'ld', '-EL', '--no-check-sections', '-nostdlib', '-T', f'build/{NAME}.ld',
         '-T', 'build/undefined_syms_auto.txt', '-T', 'build/undefined_funcs_auto.txt', '-T', 'build/strings.ld',
         '-Map', f'build/{NAME}.map', '-o', f'build/{NAME}.elf'])
    run([MIPS + 'objcopy', '-O', 'binary', f'build/{NAME}.elf', OUT])
    a, b = open(OUT, 'rb').read(), open(EXE, 'rb').read()
    if a == b:
        print(f'OK  {OUT} matches the original ({hashlib.sha1(a).hexdigest()})')
        code = ''.join(open(f).read() for f in glob.glob('src/*.c'))
        code = re.sub(r'^#ifdef NON_MATCHING$.*?^#else$', '', code, flags=re.M | re.S)
        todo, done = len(re.findall(r'^INCLUDE_ASM', code, re.M)), len(re.findall(r'^(?!static inline|typedef|struct|union|enum)\w[^\n]*\{$', code, re.M))
        return print(f'{done}/{done + todo} game functions in C')
    at = next((i for i, (x, y) in enumerate(zip(a, b)) if x != y), min(len(a), len(b)))
    sys.exit(f'MISMATCH  sizes {len(a)}/{len(b)}, first difference at file 0x{at:X} (0x{at - 0x800 + BASE:08X})')

if __name__ == '__main__': main()
