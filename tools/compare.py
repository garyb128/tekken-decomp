#!/usr/bin/env python3
"""Compile a C file and compare each function in it with the original.
  compare.py FILE.c               summary for every func_XXXXXXXX defined in FILE.c, every compiler
  compare.py FILE.c FUNC [GCC]    side-by-side diff of one function
CFLAGS in the environment overrides the build's flags.
"""
import functools, difflib, glob, os, re, subprocess, sys, tempfile
from concurrent.futures import ThreadPoolExecutor
sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
import build
flags = os.environ['CFLAGS'].split() if 'CFLAGS' in os.environ else build.CFLAGS

def resolve(cur):
    """%hi/%lo of D_XXXXXXXX plus an offset -> the plain number, so `D_80001000 + 4` equals `D_80001004`."""
    pend = {}
    for i in range(len(cur) - 1, -1, -1):
        if not (m := re.match(r'(.*?)(-?(?:0x)?[0-9a-f]+)(\(\w+\))?  (HI16|LO16) D_([0-9A-F]+)$', cur[i])): continue
        sym, imm = int(m[5], 16), int(m[2], 0)
        if m[4] == 'LO16': pend[sym] = imm; val = (sym + imm) & 0xFFFF; val -= (val & 0x8000) << 1
        else: val = ((sym + (imm << 16) + pend.get(sym, 0) + 0x8000) >> 16) & 0xFFFF
        cur[i] = m[1] + (f'0x{val:x}' if m[4] == 'HI16' else str(val)) + (m[3] or '')
    return [re.sub(r'^addiu (\w+,)zero,', r'li \1', l) for l in cur]

def dump(obj, local=()):
    """{function: [instructions, addresses resolved]}. Strings and jump tables compare equal by position
    only: `local` names the ones in the original. build.py checks their contents."""
    out, cur = {}, None
    for l in subprocess.run([build.MIPS + 'objdump', '-dr', '-z', '--no-show-raw-insn', obj], capture_output=True, text=True).stdout.split('\n'):
        if m := re.match(r'[0-9a-f]+ <(\w+)>:', l):
            if not m[1].startswith('L'): cur = out.setdefault(m[1], []); base = int(l.split()[0], 16)
        elif m := re.match(r'\s+[0-9a-f]+: (R_MIPS_\w+)\s+(\S+)', l):
            if m[2].startswith('.rodata') or m[2] in local or m[2] in shared():
                cur[-1] = re.sub(r'(,)(?:0x)?[0-9a-f]+$|(,)-?\d+(?=\()', r'\1\g<2>0', cur[-1]) + f'  {m[1][7:]} (rodata)'
            else:
                if m[1] == 'R_MIPS_26' and m[2] != '.text': cur[-1] = cur[-1].split()[0]
                cur[-1] += f'  {m[1][7:]} {m[2]}'
        elif m := re.match(r'\s+[0-9a-f]+:\s+(.*)', l):
            i = re.sub(r'\s+', ' ', m[1])
            i = re.sub(r'\b(?:0x)?([0-9a-f]+) <.*>', lambda x: f'+{int(x[1], 16) - base:x}', i)
            cur.append(i)
    return {f: resolve(c) for f, c in out.items()}

def trim(l):                                    # alignment nops after the function
    l = list(l)
    while len(l) > 2 and l[-1] == 'nop' and not l[-2].startswith(('jr', 'j ')): l.pop()
    return l

@functools.lru_cache(None)
def shared():
    """{name: C escapes} of the strings that several functions use. splat keeps each in a file of its own."""
    exe, out = open(build.EXE, 'rb').read(), {}
    used = set(re.findall(r'D_[0-9A-F]{8}', ''.join(open(p).read() for p in glob.glob('asm/nonmatchings/*/func_*.s'))))
    for p in glob.glob('asm/nonmatchings/*/D_*.s'):
        n = os.path.basename(p)[:-2]
        if f'D_{int(n[2:], 16) + 1:X}' in used: continue                                 # a table of bytes, not a string
        o = int(n[2:], 16) - build.BASE + 0x800
        b = exe[o:exe.index(b'\0', o)]
        t = open(p).read()
        words = re.findall(r'\.word (0x\w+)', t)
        if '.asciz' not in t: words = words[(len(b) + 4) // 4:]                     # what is left may only be padding
        if len(b) > 2 and words in ([], ['0x00000000']) and all(32 <= c < 127 or c in b'\n\r\t\x1b' for c in b):
            out[n] = ''.join({'\n': '\\n', '\r': '\\r', '\t': '\\t', '\x1b': '\\033', '"': '\\"', '\\': '\\\\'}.get(chr(c), chr(c)) for c in b)
    return out

def source(func, skip=()):
    """A function's assembly, with the strings and jump tables splat keeps in files of their own (but for those in `skip`)"""
    p = glob.glob(f'asm/*/*/{func}.s')[0]
    s = open(p).read()
    names = set(re.findall(r'%lo\(((?:jtbl|D)_\w+)\)', s)) - set(re.findall(r'^dlabel (\w+)', s, re.M)) - set(skip)
    for t in sorted(names, key=lambda n: n[-8:]):
        if t[0] == 'j': s += open(f'{os.path.dirname(p)}/{t}.s').read()
        elif t in shared(): s += f'\n.section .rodata\n.align 2\ndlabel {t}\n    .asciz "{shared()[t]}"\n.align 2\nenddlabel {t}\n'
    return s

def want(func, tmp, skip=()):
    s = source(func, skip)
    o = f'{tmp}/{func}.want.o'
    build.run(build.AS + ['-o', o, '-'], ('.include "include/labels.inc"\n.set noat\n.set noreorder\n' + s).encode())
    return trim(dump(o, set(re.findall(r'^dlabel (\w+)', s, re.M)))[func])

def main():
    src = os.path.abspath(sys.argv[1])
    os.chdir(build.ROOT)
    funcs = re.findall(r'^\w[\w \*]*?\b(func_[0-9A-F]{8})\([^;{]*\)\s*\{', open(src).read(), re.M)
    one = sys.argv[2:3]
    vers = sys.argv[3:4] or ([build.GCC] if one else ['2.5.7', '2.6.0', '2.6.3', '2.7.2', '2.8.1'])
    with tempfile.TemporaryDirectory() as tmp, ThreadPoolExecutor() as ex:
        def comp(v): build.compile_c(src, f'{tmp}/{v}.o', v, flags); return dump(f'{tmp}/{v}.o')
        got, orig = list(ex.map(comp, vers)), dict(zip(one or funcs, ex.map(lambda f: want(f, tmp), one or funcs)))
    if one:
        a, b = trim(got[0][one[0]]), orig[one[0]]
        for l in difflib.ndiff(b, a):
            if l[0] != '?': print(l)
        return print('MATCH' if a == b else 'DIFF  (- original, + yours)')
    print(f"{'':16}" + ''.join(f'{v:>8}' for v in vers))
    for f in funcs:
        print(f'{f:16}' + ''.join(f"{'MATCH' if trim(g[f]) == orig[f] else '%d%%' % (100 * difflib.SequenceMatcher(None, trim(g[f]), orig[f]).ratio()):>8}" for g in got))

if __name__ == '__main__': main()
