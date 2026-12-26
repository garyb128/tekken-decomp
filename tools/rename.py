#!/usr/bin/env python3
"""Give functions and globals real names, everywhere at once.
  rename.py NAMES.txt [--dry]     one `ADDRESS Name` per line, address in hex without 0x
Changes src/, include/common.h, README.md and symbol_addrs.txt. Refuses names that are taken or not valid. Run `build.py --split` afterwards.
"""
import glob, os, re, sys

os.chdir(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
C_WORDS = set('''auto break case char const continue default do double else enum extern float for goto if int long register return
short signed sizeof static struct switch typedef union unsigned void volatile while asm inline'''.split())
new = {}
for line in open(sys.argv[1]):
    if not line.split('#')[0].strip(): continue
    addr, name = line.split('#')[0].split()
    if new.setdefault(addr.upper(), name) != name: sys.exit(f'{addr}: two names, {new[addr.upper()]} and {name}')

files = {f: open(f, encoding='utf8', newline='').read() for f in sorted(glob.glob('src/*.c')) + ['include/common.h', 'README.md', 'symbol_addrs.txt']}
sym = files.pop('symbol_addrs.txt')
old = {a.upper(): n for n, a in re.findall(r'^(\w+) = 0x(\w+);', sym, re.M)}
code = '\n'.join(files.values())
heads = '\n'.join(open(f, encoding='utf8').read() for f in glob.glob('include/*'))
no_text = re.sub(r'/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\\n])*"', ' ', '\n'.join(t for f, t in files.items() if f != 'README.md') + heads + sym, flags=re.S)
words = set(re.findall(r'\w+', no_text)) | C_WORDS
funcs = set(re.findall(r'\bfunc_(\w{8})\b', code))

table, bad = {}, []
for a, n in new.items():
    was = old.get(a) or ('func_' if a in funcs else 'D_') + a
    if was == n: continue
    if not re.fullmatch(r'[A-Za-z_]\w*', n): bad.append(f'{a} {n}: not a C name')
    elif n in words: bad.append(f'{a} {n}: already used')
    elif n in table.values(): bad.append(f'{a} {n}: given twice')
    elif was not in words: bad.append(f'{a} {n}: {was} is not in the source')
    else: table[was] = n
if bad: sys.exit('\n'.join(bad))

pattern = re.compile(r'\b(' + '|'.join(sorted(table, key=len, reverse=True)) + r')\b')
sub = lambda t: pattern.sub(lambda m: table[m[1]], t)
hits = len(pattern.findall(code)) if table else 0
print(f'{len(table)} names, {hits} uses')
if '--dry' in sys.argv or not table: sys.exit()
for f, t in files.items():
    if sub(t) != t: open(f, 'w', encoding='utf8', newline='').write(sub(t))
# memory past the end of the EXE is in no splat segment, so splat needs `absolute`
note_for = lambda w: ' // type:func' if w.startswith('func_') else ' // absolute:True' if int(w[-8:], 16) >= 0x800B8000 else ''
lines = [f'{n} = 0x{w[-8:]};' + note_for(w) for w, n in table.items() if w not in old.values()]
sym = pattern.sub(lambda m: table[m[1]], sym).rstrip('\n') + '\n'
if '// Game names' not in sym: sym += '\n// Game names, worked out from the code (tools/rename.py)\n'
head, _, tail = sym.partition('// Game names')
note, _, rest = tail.partition('\n')
rest = sorted(set(rest.split('\n') + lines) - {''}, key=lambda l: l.split('= ')[1])
open('symbol_addrs.txt', 'w', encoding='utf8', newline='').write(head + '// Game names' + note + '\n' + '\n'.join(rest) + '\n')
