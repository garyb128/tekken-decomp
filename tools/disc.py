#!/usr/bin/env python3
"""List or extract files from a raw 2352-byte/sector PS1 disc image.
  disc.py IMAGE.bin                  list files
  disc.py IMAGE.bin OUTDIR NAME...   extract the named files
"""
import os, sys
f = open(sys.argv[1], 'rb')
def read(lba, size):
    out = bytearray()
    for i in range((size + 2047) // 2048):
        f.seek((lba + i) * 2352 + 24)
        out += f.read(2048)
    return bytes(out[:size])
def walk(lba, size, base=''):
    d = read(lba, size)
    p = 0
    while p < len(d):
        n = d[p]
        if n == 0:                      # records never cross a sector
            p = (p // 2048 + 1) * 2048
            continue
        name = d[p + 33:p + 33 + d[p + 32]]
        at, sz = int.from_bytes(d[p + 2:p + 6], 'little'), int.from_bytes(d[p + 10:p + 14], 'little')
        if name not in (b'\0', b'\1'):
            path = base + name.decode('ascii').split(';')[0]
            if d[p + 25] & 2: yield from walk(at, sz, path + '/')
            else: yield path, at, sz
        p += n
root = read(16, 2048)[156:190]
files = list(walk(int.from_bytes(root[2:6], 'little'), int.from_bytes(root[10:14], 'little')))
if len(sys.argv) < 3:
    for path, at, sz in files: print(f'{at:7} {sz:10} {path}')
else:
    for path, at, sz in files:
        if path in sys.argv[3:]:
            o = os.path.join(sys.argv[2], path)
            os.makedirs(os.path.dirname(o), exist_ok=True)
            open(o, 'wb').write(read(at, sz))
            print(o, sz)
