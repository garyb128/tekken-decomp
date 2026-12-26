#!/usr/bin/env python3
"""Run decomp-permuter on drafts that almost match. Solved ones become 1.0 in scratch/draft.json, ready for land.py.
  permute.py [SECONDS=60] [MIN_SCORE=0.7] [MAX_SIZE=80] [JOBS=20]
"""
import glob, json, os, re, shutil, subprocess, sys, tempfile
from concurrent.futures import ThreadPoolExecutor
import compare, draft
import build

COMPILE = '''#!/bin/sh
set -e
"{T}/gcc/{gcc}/cc1" {flags} < "$1" 2>/dev/null | python3 -S -E "{T}/maspsx/maspsx.py" --aspsx-version=2.21 -G0 --expand-div | {as_} -o "$3" -
'''
STRING = r'"(?:[^"\\]|\\.)*"'

def permute(row, seconds, root):
    f = row['func']
    d = f'{root}/{f}'
    os.makedirs(d)
    text = open(f'scratch/draft/{f}.c').read().split('#include "m2c_macros.h"\n')[-1]
    strings = []
    def lift(m):                                     # string addresses are placement, not code shape
        if m[0] not in strings: strings.append(m[0])
        return f'STR{strings.index(m[0])}'
    lifted = re.sub(STRING, lift, text)
    labels = re.findall(r'^dlabel (\w+)', open(glob.glob(f'asm/nonmatchings/*/{f}.s')[0]).read(), re.M)
    if len(labels) != len(strings): return
    for i in reversed(range(len(strings))): lifted = lifted.replace(f'STR{i}', labels[i])
    lifted = ''.join(f'extern s8 {l}[];\n' for l in labels) + lifted
    open(d + '/in.c', 'w').write(draft.HEAD.replace('#include "common.h"', '#define INCLUDE_ASM_H\n#include "common.h"') + lifted)
    open(d + '/base.c', 'wb').write(build.run([build.T + '/bin/cpp', '-P', '-undef', '-Iinclude', '-I' + os.path.dirname(os.path.dirname(os.path.abspath(__file__))) + '/include', d + '/in.c']))
    compare.want(f, d); os.rename(f'{d}/{f}.want.o', d + '/target.o')
    open(d + '/compile.sh', 'w').write(COMPILE.format(T=build.T, gcc=build.GCC, flags=' '.join(build.CFLAGS), as_=' '.join(build.AS[:-2])))
    os.chmod(d + '/compile.sh', 0o755)
    open(d + '/settings.toml', 'w').write(f'func_name = "{f}"\ncompiler_type = "gcc"\nobjdump_command = "{build.MIPS}objdump -drz -m mips:3000"\n')
    subprocess.run(['timeout', str(seconds), 'nice', build.T + '/venv/bin/python', build.T + '/permuter/permuter.py', d,
                    '--stop-on-zero', '--best-only', '--stack-diffs', '--quiet', '-j', '1'], capture_output=True, env={**os.environ, 'PATH': build.T + '/bin:' + os.environ['PATH']})
    for out in sorted(glob.glob(d + '/output-*'), key=lambda p: int(p.split('-')[-2]))[:2]:
        src = open(out + '/source.c').read()
        m = re.search(r'^[^\n;]*\b%s\([^;{]*\)\s*\{.*?^\}\n' % f, src, re.S | re.M)
        body = m[0]
        for i, l in enumerate(labels): body = re.sub(r'\b%s\b' % l, lambda _: strings[i], body)
        head = [l for l in text.split('\n') if l.endswith(';') and re.match(r'\w', l)]
        new = '\n'.join(head) + '\n\n' + re.sub(r'\)\n\{', ') {', body, count=1)
        new = re.sub(r'^( +)', lambda s: s[1] * 2, new, flags=re.M)
        s = draft.score(new, f, compare.want(f, d), d, 'final')[0]
        if s > next(r['score'] for r in json.load(open('scratch/draft.json')) if r['func'] == f):       # may have been improved meanwhile
            open(f'scratch/draft/{f}.c', 'w').write(draft.HEAD + new)
            return s

def main():
    os.chdir(build.ROOT)
    a = sys.argv[1:] + ['60', '0.7', '80', '20'][len(sys.argv) - 1:]
    seconds, low, size, jobs = int(a[0]), float(a[1]), int(a[2]), int(a[3])
    rows, names = json.load(open('scratch/draft.json')), draft.todo()
    todo = [r for r in rows if r['func'] in names and low <= r['score'] < 1 and r['size'] <= size and 'M2C_ERROR' not in open(f"scratch/draft/{r['func']}.c").read()]
    solved = better = 0
    with tempfile.TemporaryDirectory() as root, ThreadPoolExecutor(jobs) as ex:
        for r, s in zip(todo, ex.map(lambda r: permute(r, seconds, root), todo)):
            if s: r['score'] = s; solved += s == 1; better += s < 1
    latest = {r['func']: r for r in json.load(open('scratch/draft.json'))}
    latest.update({r['func']: r for r in todo if r['score'] > latest[r['func']]['score']})
    json.dump(list(latest.values()), open('scratch/draft.json', 'w'), indent=0)
    print(f'{len(todo)} tried, {solved} solved, {better} improved')

if __name__ == '__main__': main()
