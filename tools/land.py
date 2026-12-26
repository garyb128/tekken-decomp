#!/usr/bin/env python3
"""Move matching drafts from scratch/draft/ into src/. Each is re-tested inside its real file: every C function there
must still match, and the file's strings and jump tables must be unchanged. Run build.py afterwards.
  land.py            every draft marked 1.0 in scratch/draft.json
  land.py FUNC...    these drafts
"""
import glob, json, os, re, shutil, sys, tempfile
from concurrent.futures import ProcessPoolExecutor
import compare
import build

NARROW = r'\b[su](?:8|16) \w+(?=[,)])'
def as_functions(code):
    """m2c declares a function whose address is taken as data, and guesses argument lists"""
    code = re.sub(r'^extern s32 (func_\w+);$', r's32 \1();', code, flags=re.M)
    code = re.sub(r'^(extern \w+ \**\(\*\w+\))\([^()\n]*\);$', r'\1();', code, flags=re.M)
    return re.sub(r'^((?!extern|typedef|return)[a-z]\w* \**\w+)\([^()\n]+\);$', r'\1();', code, flags=re.M)

def split_draft(func):
    text = open(f'scratch/draft/{func}.c').read().split('#include "m2c_macros.h"\n')[-1]
    text = as_functions('\n'.join(l for l in text.split('\n') if not l.startswith('#include')).strip())
    m = re.match(r'(.*?)(^(?:/\*[^\n]*\*/\n)?\w[^;\n]*\b%s\([^\n]*\) \{\n.*)' % func, text, re.S | re.M)
    lines = [l for l in m[1].split('\n') if l.strip()]
    one = lambda l: [f'{d[1]} {x};' for x in d[2].split(', ')] if (d := re.match(r'(extern \w+) ([^()]*, [^()]*);$', l)) else [l]
    return [x for l in lines for x in one(l)], m[2]        # one symbol per line, so that each can clash on its own

def declared(line):
    if m := re.match(r'(?:extern |static )?(\w+ \**)\(\*(\w+)\)\(', line): return m[2], m[1] + '(*)()', ';'
    m = re.match(r'(?:extern |static )?([\w ]+?(?: ?\*+)?) ?\b(\w+)(\(|\[|;)', line)
    return m and (m[2], m[1].strip(), m[3])

def old_style(body, func):
    """Narrow parameters clash with `f()` declarations; the K&R form does not and compiles the same."""
    m = re.search(r'^(.*\b%s)\((.*)\) \{$' % func, body, re.M)
    if not re.search(NARROW, m[0]): return body
    ps = [p.strip() for p in m[2].split(',')]
    names = [re.search(r'(\w+)$', p)[1] for p in ps]
    return body.replace(m[0], f"{m[1]}({', '.join(names)}) {' '.join(p + ';' for p in ps)} {{", 1)

def owned(func):
    """Shared strings and separate jump tables that the draft writes itself"""
    text = open(f'scratch/draft/{func}.c').read()
    own = re.findall(r'^dlabel (\w+)', compare.source(func, compare.shared()), re.M)
    return [t for t in own if t[0] == 'j'] + [t for t in re.findall(r'^dlabel (D_\w+)', compare.source(func), re.M) if t in compare.shared() and t not in text]

def stolen(func, code, funcs):
    """GCC writes a string where it is first used, so an earlier user has to be in C, and spell it out, first"""
    for t in owned(func):
        if re.search(r'^(?!INCLUDE_).*\b%s\b' % t, code, re.M): return f'{t} is an extern elsewhere in the file'
        for p in glob.glob('asm/nonmatchings/*/func_*.s'):
            g = os.path.basename(p)[:-2]
            if g < func and g not in funcs and re.search(r'^INCLUDE_ASM\("[^"]*", %s\);' % g, code, re.M) and t in open(p).read(): return f'{t} belongs to {g}'

def place(code, funcs, how={}):
    """how[func]: on a clash with the file's type for a symbol, 'cast' (default), keep 'theirs', or correct the file to 'mine'"""
    code = as_functions(code)
    for f in funcs:                                     # GCC writes these now
        for t in owned(f): code = re.sub(r'^INCLUDE_RODATA\("[^"]*", %s\);\n\n?' % t, '', code, flags=re.M)
    for f in funcs:
        mark = re.search(r'^INCLUDE_ASM\("[^"]*", %s\);' % f, code, re.M)
        known = {}                                      # symbol -> (declaration, visible above this function?)
        pos = 0
        for l in code.split('\n'):
            if re.match(r'(?!INCLUDE_|typedef|struct|return|#)[a-z]\w* ', l) and (d := declared(l)): known.setdefault(d[0], (d, pos < mark.start()))
            pos += len(l) + 1
        decls, body = split_draft(f)
        for l in [l for l in decls if l.startswith('typedef') and '\n' + l + '\n' not in code]:   # another type of that name
            if (t := re.search(r'(\w+);$', l)) and re.search(r'^(?:typedef .*|\}) \**%s;$' % t[1], code, re.M):
                new = f'{t[1]}_{f[-4:]}'
                decls, body = [re.sub(r'\b%s\b' % t[1], new, x) for x in decls], re.sub(r'\b%s\b' % t[1], new, body)
        keep, retype = [], []
        for l in decls:
            if l.startswith('typedef') and '\n' + l + '\n' in code[:mark.start()]: continue
            d = declared(l)
            if not d or d[0] not in known or not l.endswith(';'): keep.append(l); continue
            old, visible = known[d[0]]
            if not visible: keep.append(f'{old[1]} {d[0]}();' if d[2] == '(' else f"extern {old[1]} {d[0]}{'[]' * (old[2] == '[')};")
            if old[1:] == d[1:] or how.get(f) == 'theirs': continue
            if how.get(f) == 'mine':
                retype.append((d[0], l))
                if not visible: keep[-1] = l
                continue
            if d[2] == '(':
                if d[1] != 'void': body = re.sub(r'(?<!\w)%s\(' % d[0], f'(({d[1]} (*)()) {d[0]})(', body)
            elif d[2] == old[2] == ';' and d[1].endswith('*') == old[1].endswith('*') and '(' not in d[1] and re.match(r'[su]\d+$|.*\*$', d[1]) \
                    and not re.search(r'(?:&|\+\+|--)%s\b(?!->)|(?<!\w)%s(?: [-+|&^*/<>]{0,2}= |\+\+|--)' % (d[0], d[0]), body):   # only read
                body = re.sub(r'(?<!\w)%s\b' % d[0], f'(({d[1]}) {d[0]})', body)
            else:
                body = re.sub(r'&%s\b(?!\[)' % d[0], f'(({d[1]} *) @{d[0]})', body)
                body = re.sub(r'(?<![@\w])%s\b' % d[0], f'(({d[1]} *) @{d[0]})' if d[2] == '[' else f'(*({d[1]} *) @{d[0]})', body).replace('@', '&')
        for sym, l in retype:
            code = re.sub(r'^(?:extern )?[a-z][\w ]*?[ *]+%s\b[^{\n]*;$' % sym, lambda _: l, code, flags=re.M)
            for t in [t for t in keep if re.match(r'typedef.*\b%s;$' % re.match(r'(?:extern )?(\w+)', l)[1], t)] if l not in keep else []:       # its type has to come first
                keep.remove(t); code = code.replace(l, t + '\n' + l, 1)
        if retype: mark = re.search(r'^INCLUDE_ASM\("[^"]*", %s\);' % f, code, re.M)
        if d := declared(body.split('\n')[1] if body.startswith('/*') else body):      # earlier callers guessed the return type
            code = re.sub(r'^[a-z][\w ]*?[ *]+%s\(\);$' % f, f'{d[1]} {f}();', code, flags=re.M)
            mark = re.search(r'^INCLUDE_ASM\("[^"]*", %s\);' % f, code, re.M)
        text = '\n'.join(keep + [''] * bool(keep)) + ('\n' if keep else '') + old_style(body, f).rstrip()
        code = code[:mark.start()] + text + code[mark.end():]
    return code

def rodata(obj):
    if b'.rodata' not in build.run([build.MIPS + 'objdump', '-h', obj]): return b'', []
    build.run([build.MIPS + 'objcopy', '-O', 'binary', '-j', '.rodata', obj, obj + '.ro'])
    data = bytearray(open(obj + '.ro', 'rb').read())
    rel = build.run([build.MIPS + 'objdump', '-r', '-j', '.rodata', obj]).decode()
    at = []
    for a, sym in re.findall(r'^([0-9a-f]{8}) R_\w+ +(\S+)', rel, re.M):
        at.append(int(a, 16))
        if sym != '.text': data[at[-1]:at[-1] + 4] = b'\1' * 4       # a named label: only its place can be compared
    return bytes(data).rstrip(b'\0'), at

def land(src, funcs):
    code = open(src).read()
    with tempfile.TemporaryDirectory() as tmp:
        def comp(text, name='t'):
            c = f'{tmp}/{name}.c'; open(c, 'w').write(text)
            build.compile_c(c, c + '.o'); return c + '.o'
        def alone(f):
            text = open(f'scratch/draft/{f}.c').read()
            want = compare.want(f, tmp, [t for t in compare.shared() if t in text])
            try: a, b = rodata(comp(text, f)), rodata(f'{tmp}/{f}.want.o')
            except SystemExit: return want, False
            if any(t[0] == 'D' for t in owned(f)):       # these sit where another function put them, so only the set counts
                a, b = [([w for w in sorted(x[0].replace(b'\1', b'\0').split(b'\0')) if w], len(x[1])) for x in (a, b)]
            return want, a == b
        want, how, ok, bad, good = {}, {}, [], [], []
        for f, (w, same) in zip(funcs, map(alone, funcs)):
            want[f] = w
            why = 'strings or tables differ' if not same else stolen(f, code, funcs)
            bad.append((f, why)) if why else good.append(f)
        strip = lambda c: re.sub(r'^INCLUDE_(ASM|RODATA)\(.*\n', '', c, flags=re.M)      # cannot affect the C functions, and slow to read
        before = {f: compare.trim(l) for f, l in compare.dump(comp(strip(code))).items()}
        def check(cand):
            text = strip(place(code, sorted(ok + cand), how))
            try: got = compare.dump(comp(text))
            except SystemExit as e: return ' '.join(l for l in str(e).split('\n')[1:] if not re.search('warning|In function|At top level', l))[:200]
            for f, w in [*before.items(), *((f, want[f]) for f in ok + cand)]:
                if compare.trim(got.get(f, [])) != w: return f'{f} differs in context'
        def attempt(cand):
            why = check(cand)
            if why is None: ok.extend(cand)
            elif len(cand) == 1:
                for how[cand[0]] in ('theirs', 'mine'):
                    if check(cand) is None: ok.extend(cand); return
                del how[cand[0]]
                bad.append((cand[0], why))
            else:
                h = len(cand) // 2
                attempt(cand[:h]); attempt(cand[h:])
        if good: attempt(good)
    if ok: open(src, 'w').write(place(code, sorted(ok), how))
    return src, ok, bad

def main():
    os.chdir(build.ROOT)
    pick = sys.argv[1:] or [r['func'] for r in json.load(open('scratch/draft.json')) if r['score'] == 1]
    jobs = []
    compare.shared()                                    # once, before the workers fork
    for src in glob.glob('src/*.c'):
        here = re.findall(r'^INCLUDE_ASM\("[^"]*", (\w+)\)', open(src).read(), re.M)
        if fs := [f for f in here if f in set(pick)]: jobs.append((src, fs))
    with tempfile.TemporaryDirectory() as inc:
        build.INCLUDE = shutil.copytree('include', inc + '/include')        # headers off the slow Windows drive
        with ProcessPoolExecutor() as ex: res = list(ex.map(land, *zip(*jobs))) if jobs else []
    for src, ok, bad in res:
        for f, why in bad: print(f'  {src} {f}: {why}')
    print(f'{sum(len(r[1]) for r in res)} landed, {sum(len(r[2]) for r in res)} rejected')

if __name__ == '__main__': main()
