#!/usr/bin/env python3
"""Rename struct members. Clang says which struct every `x->f2C` belongs to, so equal names in other structs stay.
  fields.py LIST.txt [--dry]      one `FILE STRUCT OLD NEW` per line, FILE without src/ and .c
Needs clang (set CLANG if it is not in PATH). Run build.py afterwards.
"""
import collections, json, os, re, shutil, subprocess, sys
from concurrent.futures import ThreadPoolExecutor

os.chdir(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.setrecursionlimit(20000)
CLANG = os.environ.get('CLANG') or shutil.which('clang') or 'C:/Program Files/LLVM/bin/clang.exe'
FLAGS = '''--target=mipsel-linux-gnu -march=mips1 -std=gnu89 -w -ferror-limit=0 -Wno-error=incompatible-pointer-types
-Wno-error=int-conversion -fsyntax-only -ffreestanding -Iinclude -D_LANGUAGE_C -Xclang -ast-dump=json'''.split()

def members(path):
    """(struct, member, byte offset of the name) for every declaration and use in the file itself"""
    tree = json.loads(subprocess.run([CLANG] + FLAGS + [path], capture_output=True).stdout)
    here, owner, name, fields, found = [None], {}, {}, {}, []
    def seen(loc):                    # clang only writes `file` when it changes
        for k in ('spellingLoc', 'expansionLoc'):
            if k in loc: seen(loc[k])
        if 'file' in loc: here[0] = loc['file']
        s = loc.get('spellingLoc', loc)
        return s.get('offset')
    def tag(n):                       # the struct a typedef names
        while n:
            d = n.get('ownedTagDecl') or n.get('decl')
            if d: return d['id']
            n = (n.get('inner') or [None])[0]
    def walk(n, rec):
        at = seen(n['loc']) if 'loc' in n else None
        mine, kind = here[0] and os.path.normpath(here[0]) == os.path.normpath(path), n.get('kind')
        if kind == 'RecordDecl': rec = n['id']; name.setdefault(rec, n.get('name'))
        elif kind == 'FieldDecl':
            fields[n['id']] = rec, n.get('name')
            if mine: found.append((n['id'], at))
        elif kind == 'TypedefDecl' and not n['type']['qualType'].endswith('*'):
            t = tag((n.get('inner') or [None])[0])
            if t in name and not name[t]: name[t] = n['name']
        if 'range' in n:
            seen(n['range'].get('begin', {})); end = seen(n['range'].get('end', {}))
            if kind == 'MemberExpr' and end is not None and os.path.normpath(here[0]) == os.path.normpath(path): found.append((n['referencedMemberDecl'], end))
        for c in n.get('inner', []): walk(c, rec)
    walk(tree, None)
    return {(name[fields[i][0]], fields[i][1], at) for i, at in found if i in fields}

def main():
    want = collections.defaultdict(dict)
    for l in open(sys.argv[1]):
        if l.split('#')[0].strip():
            f, s, old, new = l.split('#')[0].split()
            if want[f].setdefault((s, old), new) != new: sys.exit(f'{f} {s}.{old}: two names')
    paths = {f: f'src/{f}.c' for f in want}
    with ThreadPoolExecutor(4) as ex: got = dict(zip(paths, ex.map(members, paths.values())))
    out, bad, total = {}, [], 0
    for f, path in paths.items():
        have = collections.defaultdict(set); edits = {}
        for s, m, at in got[f]: have[s].add(m)
        for (s, old), new in want[f].items():
            if old not in have[s]: bad.append(f'{f} {s}.{old}: no such member')
            left = have[s] - {o for (t, o) in want[f] if t == s}
            if new in left or [n for (t, _), n in want[f].items() if t == s].count(new) > 1: bad.append(f'{f} {s}.{new}: already used')
        text = open(path, 'rb').read()
        for s, m, at in got[f]:
            if (s, m) not in want[f]: continue
            if text[at:at + len(m)] != m.encode(): bad.append(f'{f} {s}.{m}: not found at byte {at}')
            elif edits.setdefault(at, (m, want[f][s, m])) != (m, want[f][s, m]): bad.append(f'{f} byte {at}: a macro uses {m} for two structs')
        for at in sorted(edits, reverse=True):
            old, new = edits[at]
            text = text[:at] + new.encode() + text[at + len(old):]
        out[path] = text; total += len(edits)
    if bad: sys.exit('\n'.join(bad))
    print(f'{sum(map(len, want.values()))} members, {total} places')
    if '--dry' not in sys.argv:
        for path, text in out.items(): open(path, 'wb').write(text)

if __name__ == '__main__': main()
