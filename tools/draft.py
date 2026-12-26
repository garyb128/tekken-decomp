#!/usr/bin/env python3
"""Draft C with m2c for functions still in assembly, and test each draft against the original.
  draft.py [MIN-MAX]    write the best draft of each function to scratch/draft/, summary to scratch/draft.json
"""
import collections, difflib, glob, json, os, re, shutil, signal, sys, tempfile
from concurrent.futures import ProcessPoolExecutor
import compare
import build, m2c_scaled

STYLES = [[], ['--no-andor'], ['--gotos-only'], ['--no-unk-inference'], ['--no-switches', '--no-andor'],
          ['--reg-vars', 'v0,v1'], ['--reg-vars', 's0,s1,s2,s3'], ['--no-casts']]
HEAD = '#include "common.h"\n#include "m2c_macros.h"\n\n'

def todo():
    return set(re.findall(r'INCLUDE_ASM\("[^"]*", (\w+)\)', ''.join(open(f).read() for f in glob.glob('src/*.c'))))

def stack_buffers(text, asm):
    """m2c declares only the first word of a struct or array on the stack. Give each address-taken slot its whole range."""
    taken = sorted({int(x, 16) for x in re.findall(r'&sp([0-9A-F]+)\b', text)})
    if not taken: return text
    frame = re.search(r'addiu +\$sp, \$sp, -(0x[0-9A-F]+)', asm)
    if not frame: return text
    frame = int(frame[1], 16)
    saved = [int(x, 16) for x in re.findall(r'sw +\$(?:ra|s\d|fp), (0x[0-9A-F]+)\(\$sp\)', asm)]
    top = min(saved + [frame])
    ends = taken[1:] + [top]
    size = {'lb': 's8', 'lbu': 'u8', 'sb': 's8', 'lh': 's16', 'lhu': 'u16', 'sh': 's16'}
    def slot(off):
        op = re.search(r'\b([ls][bhw]u?) +\$\w+, 0x%X\(\$sp\)' % off, asm)
        return size.get(op[1], 's32') if op else 's32'
    decls = ''
    for a, b in zip(taken, ends):
        if b <= a: continue
        decls += f'    s32 sp{a:X}[{(b - a + 3) // 4}];\n'
        text = re.sub(r'^    [\w ]+[ *]sp%X;\n' % a, '', text, flags=re.M)
        text = re.sub(r'&sp%X\b' % a, f'@{a:X}', text)
        for off in range(a, b):
            text = re.sub(r'^    [\w ]+[ *]sp%X;\n' % off, '', text, flags=re.M)
            t = slot(off)
            new = f'@{a:X}[{(off - a) // 4}]' if t == 's32' and (off - a) % 4 == 0 else f'M2C_FIELD(@{a:X}, {t} *, 0x{off - a:X})'
            text = re.sub(r'(?<!&)\bsp%X\b(?!\[)' % off, new, text)
    return text.replace('@', 'sp').replace(') {\n', ') {\n' + decls, 1)

def tidy(text, asm):
    """Fix what m2c gets wrong for this compiler."""
    text = re.sub(r'^ +\w+ = saved_reg_\w+;\n', '', text, flags=re.M)      # read before it was ever set
    text = text.replace('*(void *)0x', '*(s32 *)0x')
    text = re.sub(r'&(D_[0-7]?[0-9A-F]{1,6})\b', lambda m: '(s32 *)0x' + m[1][2:], text)       # constants mistaken for addresses
    text = re.sub(r'^extern .*\bD_[0-7]?[0-9A-F]{1,6};\n', '', text, flags=re.M)
    text = stack_buffers(text, asm)
    text = re.sub(r'^( +)(.+?) = \(\2 & 0xFF000000\) \| \((?:\([su]32\) )?(.*) & 0xFFFFFF\);$',
                  lambda m: f'{m[1]}((P_TAG *) {m[2][1:] if m[2][0] == "*" else "&" + m[2]})->addr = (u32) {m[3]};', text, flags=re.M)
    text = re.sub(r'^( +)(.+?) = \(\2 & 0xFF000000\) \| 0xFFFFFF;$',
                  lambda m: f'{m[1]}((P_TAG *) {m[2][1:] if m[2][0] == "*" else "&" + m[2]})->addr = 0xFFFFFF;', text, flags=re.M)
    text = re.sub(r' */\* (?:extern|static|warning.*?|irregular|const|compiler-managed)[^*]*\*/', '', text)
    head, brace, body = text.partition(') {\n')
    lines = head.split('\n')
    used = body
    for i, l in enumerate(lines[:-1]):
        if m := re.match(r'(?:static )?([\w ]+?\**) ?\b((?:func_|[A-Z]\w*?)\w*)\(.*\);$', l):  # argument lists are guesses
            ret = 's32' if m[1] in ('void', 'M2C_UNK') and re.search(r'(?:[=(,!<>&|+*/-]|return) *(?:\(\w+ \**\) *)?%s\(' % m[2], used) else m[1]
            lines[i] = f"{'s32' if ret == 'M2C_UNK' else ret}{'' if ret.endswith('*') else ' '}{m[2]}();"
    text = '\n'.join(lines) + brace + body
    return text.replace('M2C_UNK *', 's32 *').replace('M2C_UNK ', 's32 ').strip() + '\n'

def early_return(text):
    """x = A; ... return x;   ->   return A; where the assignment ends a block that falls through to the return"""
    m = re.search(r'\n    return (\w+);\n\}\n$', text)
    if not m: return None
    v, lines = m[1], text[:m.start() + 1].split('\n')
    changed = False
    def end(i, depth):                      # lines[i] closes a block that is followed only by the return
        nonlocal changed
        pad = '    ' * (depth + 1)
        j = i - 1
        if a := re.match(rf'{pad}{v} = (.*);$', lines[j]):
            lines[j] = f'{pad}return {a[1]};'; changed = True
        elif lines[j] == pad + '}': block(j, depth + 1)
    def block(i, depth):
        end(i, depth)
        pad = '    ' * depth
        while i > 0:
            i -= 1
            if lines[i].startswith(pad + '} else'): end(i, depth)
            elif re.match(pad + r'\S', lines[i]): return
    k = len(lines) - 1
    while k > 0 and not lines[k]: k -= 1
    if lines[k] == '    }': block(k, 1)
    return '\n'.join(lines).rstrip('\n') + f'\n    return {v};\n}}\n' if changed else None

def merge_steps(text):
    """t = v + 1; v = t; ... t ...   ->   v = v + 1; ... v ..."""
    for m in re.finditer(r'^( +)(temp_\w+) = ([^;\n]*);\n', text, re.M):
        t = m[2]
        if len(re.findall(rf'^ *{t} = ', text, re.M)) != 1: continue
        rest = text[m.end():]
        c = re.search(rf'^ *([^=\n;]+?) = (?:\([su]\d+\) )?{t};\n', rest, re.M)
        if not c or not re.search(rf'(?<!\w){re.escape(c[1])}(?!\w)', m[3]): continue
        between = rest[:c.start()]
        if re.search(rf'\b{t}\b|[{{}}]|(?<!\w){re.escape(c[1])}(?!\w)', between): continue
        after = re.sub(rf'\b{t}\b', lambda _: c[1], rest[c.end():])
        text = text[:m.start()] + between + f'{m[1]}{c[1]} = {m[3]};\n' + after
        return merge_steps(re.sub(rf'^ +[\w ]+[ *]{t};\n', '', text, count=1, flags=re.M))
    return text

def inline_temps(text):
    """t = expr; next statement uses t once   ->   put expr there"""
    for m in re.finditer(r'^ +(temp_\w+) = ([^;\n]*);\n', text, re.M):
        t, rest = m[1], text[m.end():]
        if len(re.findall(rf'\b{t}\b', text)) != 3 or not re.search(rf'\b{t}\b', rest.split('\n')[0]): continue
        rest = re.sub(rf'\b{t}\b', lambda _: f'({m[2]})', rest, count=1)
        return inline_temps(re.sub(rf'^ +[\w ]+[ *]{t};\n', '', text[:m.start()] + rest, count=1, flags=re.M))
    return text

def widen(text): return re.sub(r'^(    )[su](?:8|16) ((?:temp|var)_\w+;)', r'\1s32 \2', text, flags=re.M)

def loops(text):
    """label: ... goto label   ->   do { } while"""
    return re.sub(r'^loop_(\d+):\n((?:(?!^\w).*\n)*?)^( +)if \((.*)\) \{\n +goto loop_\1;\n +\}\n',
                  lambda m: f'    do {{\n{m[2]}    }} while ({m[4]});\n', text, flags=re.M)

def if_else(text):
    """v = A; if (c) { v = B; }   ->   if (c) { v = B; } else { v = A; }"""
    return re.sub(r'^( +)(\w+) = ([^;\n]*);\n\1if \((.*)\) \{\n((?:\1    .*\n)*?)\1    \2 = ([^;\n]*);\n\1\}\n',
                  lambda m: m[0] if re.search(rf'\b{m[2]}\b', m[4] + m[5]) else
                  f'{m[1]}if ({m[4]}) {{\n{m[5]}{m[1]}    {m[2]} = {m[6]};\n{m[1]}}} else {{\n{m[1]}    {m[2]} = {m[3]};\n{m[1]}}}\n', text, flags=re.M)

def swap_or(text):
    """a | b   ->   b | a, for simple parenthesised operands"""
    return re.sub(r'\(([^()|&]+|\([^()]*\)) \| ([^()|&]+|\([^()]*\))\)', r'(\2 | \1)', text)

def swap_return(text):
    """if (c) { return a; } return b;   ->   if (!c) { return b; } return a;"""
    flip = {'==': '!=', '!=': '==', '<': '>=', '>=': '<', '>': '<=', '<=': '>'}
    return re.sub(r'^    if \(([^&|()]*?) (==|!=|<|>|<=|>=) ([^&|()]*)\) \{\n        return (.*);\n    \}\n    return (.*);\n\}',
                  lambda m: f'    if ({m[1]} {flip[m[2]]} {m[3]}) {{\n        return {m[5]};\n    }}\n    return {m[4]};\n}}', text, flags=re.M)

REWRITES = (merge_steps, inline_temps, if_else, early_return, widen, loops, swap_or, swap_return)

def pad_stack(text, extra):
    return text.replace(') {\n', f') {{\n    s32 pad[{extra // 4}];\n', 1)

def score(text, func, want, tmp, name):
    c = f'{tmp}/{name}.c'
    open(c, 'w').write(HEAD + text)
    try: build.compile_c(c, c + '.o')
    except SystemExit as e: return -1, re.sub(r'^.*?\n', '', str(e))[:300], text
    got = compare.trim(compare.dump(c + '.o').get(func, []))
    frame = [next((int(l.split(',')[-1]) for l in x if l.startswith('addiu sp,sp,-')), 0) for x in (got, want)]
    if frame[1] < frame[0] and ' pad[' not in text:            # the original had unused locals
        t = pad_stack(text, frame[0] - frame[1])
        return max(score(t, func, want, tmp, name), (difflib.SequenceMatcher(None, got, want, autojunk=False).ratio(), '', text))
    return (1.0 if got == want else min(.999, difflib.SequenceMatcher(None, got, want, autojunk=False).ratio())), '', text

def draft(path, low, high):
    func = os.path.basename(path)[:-2]
    asm = compare.source(func)
    size = len(re.findall(r'^\s+/\* [0-9A-F]+ [0-9A-F]{8} [0-9A-F]{8} \*/  ', asm, re.M))
    if not low <= size <= high: return
    best = (-2, '', '')
    with tempfile.TemporaryDirectory() as tmp:
        want = compare.want(func, tmp)
        whole = f'{tmp}/{func}.s'; open(whole, 'w').write(asm)
        seen, tried = {}, []
        def test(t):
            if t not in seen: seen[t] = score(t, func, want, tmp, f'd{len(seen)}')[:3]
            return seen[t]
        try:
            for style in STYLES if size < 400 else STYLES[:2]:
                out = m2c_scaled.decompile(whole, style)
                if f'{func}(' not in out: best = max(best, (-1.5, 'm2c: ' + out[:300], '')); continue
                text = tidy(out, asm)
                if size < 8 and re.search(r'sw +\$a1, 0x4\(\$sp\)', asm): text = f'void {func}(char *fmt, ...) {{\n}}\n'
                tried.append(test(text))
                if tried[-1][0] == 1: break
            old = f'scratch/draft/{func}.c'                # an earlier result, maybe improved by hand or permute.py
            if os.path.exists(old) and func in (t := open(old).read()): tried.append(test(t.split('#include "m2c_macros.h"\n')[-1].replace('#include "common.h"\n', '')))
            tried.sort(key=lambda b: -b[0])
            for start in tried[:2]:                      # climb from the best two drafts
                here = start
                while 0 <= here[0] < 1:
                    nxt = max((test(v) for fn in REWRITES if (v := fn(here[2])) and v != here[2]), key=lambda b: b[0], default=here)
                    if nxt[0] <= here[0]: break
                    here = nxt
                best = max(best, here, key=lambda b: b[0])
                if best[0] == 1: break
        except TimeoutError: best = max([best, *seen.values()], key=lambda b: b[0])
    open(f'scratch/draft/{func}.c', 'w').write(HEAD + best[2])
    return dict(func=func, file=path.split('/')[-2], size=size, score=best[0], error=best[1])

def guarded(path, low, high):
    def stop(*_): raise TimeoutError
    signal.signal(signal.SIGALRM, stop); signal.alarm(45)
    try: return draft(path, low, high)
    except Exception as e: return dict(func=os.path.basename(path)[:-2], file='', size=0, score=-3, error=repr(e))
    finally: signal.alarm(0)

def main():
    os.chdir(build.ROOT)
    os.makedirs('scratch/draft', exist_ok=True)
    (low, high), names = map(int, sys.argv[1].split('-')) if len(sys.argv) > 1 else (0, 10**6), todo()
    paths = [p for p in sorted(glob.glob('asm/nonmatchings/*/*.s'), key=os.path.getsize, reverse=True) if os.path.basename(p)[:-2] in names]
    compare.shared()                                    # once, before the workers fork
    with tempfile.TemporaryDirectory() as inc:
        build.INCLUDE = shutil.copytree('include', inc + '/include')        # headers off the slow Windows drive
        with ProcessPoolExecutor(os.cpu_count() - 4) as ex: rows = [r for r in ex.map(guarded, paths, [low] * len(paths), [high] * len(paths)) if r]
    old = json.load(open('scratch/draft.json')) if os.path.exists('scratch/draft.json') else []
    done = {r['func'] for r in rows}
    json.dump(rows + [r for r in old if r['func'] in names - done], open('scratch/draft.json', 'w'), indent=0)
    for lo, hi in ((0, 10), (10, 25), (25, 50), (50, 100), (100, 200), (200, 10**6)):
        q = [r['score'] for r in rows if lo < r['size'] <= hi]
        print(f'{lo:4}-{hi if hi < 10**6 else "":4} {len(q):4} functions  {sum(s == 1 for s in q):4} match  {sum(.9 <= s < 1 for s in q):4} close  {sum(s < 0 for s in q):4} fail to compile')
    errs = collections.Counter(re.sub(r"^.*?:\d*:? ?|[`'][^']*'", '', l) for r in rows if r['score'] < 0 for l in r['error'].split('\n')[:3] if l and 'n function' not in l)
    print(errs.most_common(8))
    for r in rows:
        if r['score'] == -3: print('crashed:', r['func'], r['error'])

if __name__ == '__main__': main()
