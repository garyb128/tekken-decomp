#!/usr/bin/env python3
"""Simplify machine-made C without changing the compiled code: redundant brackets, raw offsets, `new_var` copies,
no-op assignments, `do { } while (0)`. Every edit is compiled, and dropped if a single instruction changes.
  tidy.py [FILE...]      FILE without src/ and .c, default all but boot
"""
import os, re, sys
from concurrent.futures import ProcessPoolExecutor

os.chdir(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, '.')
import build

SIZE = {'u8': 1, 's8': 1, 'u16': 2, 's16': 2, 'u32': 4, 's32': 4, 'void *': 4}
TYPE = re.compile(r'(?:(?:un)?signed|const|volatile|struct|void|char|short|int|long|[us](?:8|16|32)|M2C_UNK)\b.*|\w+ \*+|.*\(\*+\).*')
PRIMARY = re.compile(r'(?:&?\w+|\(\(\w+ \*+\) \w+\))(?:->\w+|\.\w+|\[[\w+\- ]*\])*')

def compiled(name, text):
    c = f'build/tidy_{name}.c'; o = c + '.o'
    open(c, 'w', encoding='utf8', newline='').write(text)
    try:
        build.compile_c(c, o)
        return build.run([build.MIPS + 'objdump', '-r', '-s', '-j', '.text', '-j', '.rodata', '-j', '.data', o])
    except SystemExit: return None
    finally:
        for f in (c, o):
            if os.path.exists(f): os.remove(f)

def functions(t):
    for m in re.finditer(r'^[A-Za-z_][^;{}\n]*?\b(\w+)\([^;{}\n]*\)[^{}\n=]*\{[ \t]*\r?$', t, re.M):
        yield m[1], m.start(), t.find('\n}', m.end()) + 2

def close(t, i):
    d = 0
    for j in range(i, len(t)):
        d += (t[j] in '({[') - (t[j] in ')}]')
        if d == 0: return j
    return -1

def edits(u):
    """simpler versions of the function, as (start, end, text)"""
    for m in re.finditer(r'\(', u):                                  # brackets
        i = m.start(); j = close(u, i); inner = u[i + 1:j]; before = u[:i].rstrip(); after = u[j + 1:].lstrip()
        if j < 0 or not inner or re.search(r'\w$', before) and not before.endswith('return') or TYPE.fullmatch(inner): continue
        alone = re.search(r'[(,\[=]$|\breturn$', before) and after[:1] in tuple('),;]')
        simple = PRIMARY.fullmatch(inner) and (after[:1] in tuple('),;]?:') or re.match(r'(?:[-+*/%&|^<>=!]=?|[<>&|]{2}|\?) ', after))
        unary = re.match(r'\*\(|\*?\(\w+(?: \*+)?\) ', inner) and re.search(r' [-+*/%&|^<>=!]+$|[(,=]$|return$', before) and not re.search(r'\) .* ', inner)
        if (alone or simple or unary) and not re.match(r'\s*\{', u[j + 1:]): yield i, j + 1, inner
    for m in re.finditer(r'\*\(?\((\w+ \*?)\*\) ?\(\(?\(s8 \*\) ', u):  # *(T *) ((s8 *) p + 8)
        i = u.find('((', m.start() + 1) if u[m.start() + 1] == '(' and u[m.start() + 2] == '(' else m.start()
        outer = u[m.start() + 1:m.start() + 3] == '(('
        s = m.start() + 1 if outer else u.find(') (', m.start()) + 2
        e = close(u, s) + 1; whole = u[m.start():e]
        x = re.fullmatch(r'\*\(?\((\w+ \*?)\*\) \(\(?\(s8 \*\) (.+?)\)? \+ (0x[0-9A-Fa-f]+|\d+)\)\)?', whole)
        if not x: continue
        size = SIZE.get(x[1].strip()); n = int(x[3], 0)
        p = x[2][1:-1] if x[2][0] == '(' and close(x[2], 0) == len(x[2]) - 1 else x[2]
        if size and n % size == 0 and re.fullmatch(r'[\w>.\-\[\]]+', p):
            k = n // size; k = hex(k).replace('x', 'X').upper().replace('0X', '0x') if k > 9 else k
            yield m.start(), e, f'{p}[{k}]'
            yield m.start(), e, f'(({x[1].strip()} *) {p})[{k}]'
    for m in re.finditer(r'(?<= = )\(([us](?:8|16|32)|void \*+)\) ', u): yield m.start(), m.end(), ''
    for m in re.finditer(r'\*\((\w+ \*+)\) \(\(s8 \*\) (&?\w+) \+ \(?(\w+) \* (\d+)\)?\)', u):  # *(T *) ((s8 *) &g + i * 4)
        if SIZE.get(m[1][:-1].strip()) == int(m[4]): yield m.start(), m.end(), f'(({m[1]}) {m[2]})[{m[3]}]'
    for m in re.finditer(r'\*\(\((\w+ \*+)\) (\((?:0 \+ )?\(s8 \*\) )', u):                      # *((T *) (...))
        j = close(u, m.start() + 1); yield m.start(), j + 1, f'*({m[1]}) ' + u[m.start(2):j].replace('(0 + ', '(', 1)
    for v in sorted(set(re.findall(r'\(\(\w+ \*+\) (\w+)\)', u))):    # give the pointer its real type
        ts = set(re.findall(rf'\(\((\w+ \*+)\) {v}\)', u)); d = re.search(rf'\b(?:void|[us](?:8|16|32)|M2C_UNK) \*{v}\b(?=[;)]|, \w+ )', u)
        if len(ts) == 1 and d:
            ty = ts.pop(); n = u[:d.start()] + ty + v + u[d.end():]
            yield 0, len(u), n.replace(f'(({ty}) {v})', v)
    for m in re.finditer(r'^[ \t]*(\w+)(?: = \1)?;[ \t]*\r?\n', u, re.M):     # x = x;  x;
        if m[1] not in ('return', 'break', 'continue'): yield m.start(), m.end(), ''
    for m in re.finditer(r'\bdo\s*\{', u):                            # do { } while (0)
        j = close(u, m.end() - 1); w = re.match(r'\s*while \(0\);', u[j + 1:])
        if w: yield m.start(), j + 1 + w.end(), u[m.end():j].strip()
    for v in sorted(set(re.findall(r'\bnew_var\w*', u))):             # copies
        a = list(re.finditer(rf'(?<![\w.>])(\(?){v} = ', u))
        if len(a) != 1: continue
        i = a[0].start(); d = re.search(rf'^[ \t]*[\w ]+?[ *]+{v};[ \t]*\r?\n', u, re.M)
        if not d: continue
        if a[0][1]: j = close(u, i) + 1; value = u[a[0].end():j - 1]; put = f'({value})'
        else:
            j = u.find(';', i) + 1; value = u[a[0].end():j - 1]; put = ''
            i = u.rfind('\n', 0, i) + 1; j = u.find('\n', j) + 1
        w = value if PRIMARY.fullmatch(value) else f'({value})'
        n = u[:i] + put + u[j:]
        n = n.replace(d[0], '', 1)
        yield 0, len(u), re.sub(rf'\b{v}\b', lambda _: w, n)
        ty = d[0].strip()[:-len(v) - 1].strip()
        if '*' not in ty: yield 0, len(u), re.sub(rf'\b{v}\b', lambda _: f'(({ty}) {w})', n)

def tidy(name):
    path = f'src/{name}.c'; text = start = open(path, encoding='utf8', newline='').read()
    whole = compiled(name, text); count = [0, 0]
    def same(v):
        if v in seen: return False
        seen.add(v); count[1] += 1
        return compiled(name, head + v + '\n') == goal
    def apply(u, es):
        for s, e, new in reversed(es): u = u[:s] + new + u[e:]
        return u
    def best(u, es, kept):            # all at once, on failure halve
        if not es: return kept
        if same(apply(u, sorted(kept + es))): count[0] += len(es); return kept + es
        if len(es) == 1: return kept
        h = len(es) // 2
        return best(u, es[h:], best(u, es[:h], kept))
    for i in range(len(list(functions(text)))):
        fs = list(functions(text)); head = ''; at = 0; seen = set()
        for _, a, b in fs[:i]:        # the other bodies do not matter here, leaving them out is faster
            head += text[at:text.find('{', a) + 1] + '}'; at = b
        head += text[at:fs[i][1]]; head = re.sub(r'^INCLUDE_\w+\(.*\);', '', head, flags=re.M)
        goal = compiled(name, head + text[fs[i][1]:fs[i][2]] + '\n')
        if goal is None: continue
        for _ in range(12):
            fn, a, b = list(functions(text))[i]; u = first = text[a:b]
            for turn in 0, 1:         # turn 1: the second choice where the first failed
                small = []; last = {}
                for s, e, new in edits(u):
                    if e - s == len(u): continue
                    if (s, e) in last and turn == 0: continue
                    last[s, e] = new
                end = 0
                for (s, e), new in sorted(last.items()):
                    if s >= end: small.append((s, e, new)); end = e
                u = apply(u, sorted(best(u, small, [])))
            for s, e, new in edits(u):
                if e - s == len(u) and new != u and same(new): u = new; count[0] += 1; break
            if u == first: break
            text = text[:a] + u + text[b:]
    if text != start:
        assert compiled(name, text) == whole, name
        open(path, 'w', encoding='utf8', newline='').write(text)
    return name, *count

if __name__ == '__main__':
    names = sys.argv[1:] or sorted((f[:-2] for f in os.listdir('src') if f.endswith('.c') and f != 'boot.c'), key=lambda f: -os.path.getsize(f'src/{f}.c'))
    with ProcessPoolExecutor(6) as ex:
        for r in ex.map(tidy, names): print('%s: %d simplified, %d tried' % r, flush=True)
