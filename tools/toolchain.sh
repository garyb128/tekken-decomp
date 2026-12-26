#!/bin/bash
# Installs the whole PS1 decomp toolchain under one user folder. No root.
#   bash tools/toolchain.sh          (Ubuntu / WSL)
# Remove it by deleting $PSX_TOOLCHAIN (default ~/psx-decomp).
set -euo pipefail
T=${PSX_TOOLCHAIN:-$HOME/psx-decomp}
mkdir -p "$T"/{dl,gcc,deb,bin}

# --- PS1 builds of old GCC (decompals/old-gcc 0.14), checked against the release digests
while read -r v sum; do
  [ -x "$T/gcc/$v/cc1" ] && continue
  curl -fsSL -o "$T/dl/gcc-$v.tgz" "https://github.com/decompals/old-gcc/releases/download/0.14/gcc-$v-psx.tar.gz"
  echo "$sum  $T/dl/gcc-$v.tgz" | sha256sum -c -
  mkdir -p "$T/gcc/$v" && tar xzf "$T/dl/gcc-$v.tgz" -C "$T/gcc/$v"
done <<'V'
2.5.7 d20796808bbc2e378512194e574ca49b2b96daddbcb717b3ddf3136405dee6ca
2.6.0 401ddd000d5cb7587a661cf59ebdec1ad60013301171017fed0036c401224a17
2.6.3 8c90a04d5a70451d3f63474e383045e429d5048865fe0bc5b85550dd556d48e6
2.7.2 e1eba1aa0cb449ec7f09c02f66678af66734aeb2248d5068054b5b882ecae510
2.8.1 cf3c28a7ecf0b1a52c98001a8c6d7cb01888f15b4eba2413b7ecb3c5e4ac990a
V

# --- Sony NEWS-OS MIPS C 2.11 (gage-marshall/newscc 0.2.0), for src/boot.c only
if [ ! -x "$T/newscc/usr/bin/cc" ]; then
  curl -fsSL -o "$T/dl/newscc.zip" https://github.com/gage-marshall/newscc/releases/download/v0.2.0/newscc-linux-x86_64.zip
  echo "50ee320200f3c6ab621e8639583f75dede713be00bd9ed5ccbc6419e0793555d  $T/dl/newscc.zip" | sha256sum -c -
  python3 -I - "$T/dl/newscc.zip" "$T/newscc" <<'P'
import os, stat, sys, zipfile
z, root = zipfile.ZipFile(sys.argv[1]), os.path.realpath(sys.argv[2])
for i in z.infolist():
    mode, p = i.external_attr >> 16, os.path.join(root, i.filename)
    if i.is_dir(): continue
    os.makedirs(os.path.dirname(p), exist_ok=True)
    if stat.S_ISLNK(mode):   # zipfile does not make links; skip the ones into /sys, the build does not need them
        to = z.read(i).decode()
        if os.path.realpath(os.path.join(os.path.dirname(p), to)).startswith(root + '/') and not os.path.lexists(p): os.symlink(to, p)
    else:
        with open(p, 'wb') as f: f.write(z.read(i))
        os.chmod(p, mode & 0o755 | 0o600)
P
fi

# --- MIPS binutils, cpp and chdman: Ubuntu packages, unpacked instead of installed
if [ ! -x "$T/bin/cpp" ]; then
  A="$T/apt"; mkdir -p "$A"/{lists/partial,cache/archives/partial}
  O=(-o "Dir::State::Lists=$A/lists" -o "Dir::Cache=$A/cache" -o Debug::NoLocking=1 -o APT::Sandbox::User="$(id -un)")
  apt-get "${O[@]}" update -qq
  pkgs=$(apt-get "${O[@]}" install -s --no-install-recommends binutils-mips-linux-gnu cpp mame-tools | awk '/^Inst/{print $2}')
  echo "unpacking:" $pkgs
  (cd "$T/dl" && apt-get "${O[@]}" download -qq $pkgs)
  for d in "$T"/dl/*.deb; do dpkg -x "$d" "$T/deb"; done
  L=$(find "$T/deb" -name '*.so*' -printf '%h\n' | sort -u | paste -sd:)
  for b in "$T"/deb/usr/bin/mips-linux-gnu-{as,ld,ld.bfd,objcopy,objdump,nm,readelf,ar,strip} "$T"/deb/usr/bin/{chdman,cpp}; do
    printf '#!/bin/sh\nLD_LIBRARY_PATH="%s" exec "%s" "$@"\n' "$L" "$b" > "$T/bin/$(basename "$b")"
    chmod +x "$T/bin/$(basename "$b")"
  done
fi

# --- Python side: versions pinned, a different spimdisasm renders asm differently
if [ ! -x "$T/venv/bin/splat" ]; then
  python3 -m venv --without-pip "$T/venv"
  curl -fsSL https://bootstrap.pypa.io/get-pip.py | "$T/venv/bin/python" - -q
  "$T/venv/bin/pip" install -q 'splat64[mips]==0.50.0' spimdisasm==1.42.4 rabbitizer==1.16.2 pycparser
fi
if [ ! -d "$T/maspsx" ]; then
  git clone -q https://github.com/mkst/maspsx "$T/maspsx"
  git -C "$T/maspsx" checkout -q b2f31e92
fi
if [ ! -d "$T/m2c" ]; then
  git clone -q https://github.com/matt-kempster/m2c "$T/m2c"
  git -C "$T/m2c" checkout -q 708d2d2c
fi
if [ ! -d "$T/permuter" ]; then
  git clone -q https://github.com/simonlindholm/decomp-permuter "$T/permuter"
  git -C "$T/permuter" checkout -q 860b6d95
  "$T/venv/bin/pip" install -q toml Levenshtein
fi
echo "toolchain ready in $T"
