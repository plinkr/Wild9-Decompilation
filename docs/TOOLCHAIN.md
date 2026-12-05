# Installing the toolchain by hand

`make toolchain` installs three compilers and GNU binutils 2.42 into
`tools/toolchain/`; the steps below do the same by hand. "Matching" in
`README.md` says which compiler builds which code. Nothing is built from
source and nothing is installed system-wide.

You need an x86_64 Linux host with `curl`, `sha256sum`, `ar` (GNU binutils)
and `tar` with zstd support. Run every command from the repository root.

## GCC 2.8.1 PSX

Builds the game code; the Makefile also preprocesses every source with its
`cpp`. Install the precompiled build from `decompals/old-gcc` release `0.17`,
whose archive holds the binaries at its top level:

```bash
install_old_gcc() (
    set -e
    version="$1"
    sha256="$2"
    dest="$PWD/tools/toolchain/gcc-$version-psx"
    tmp="$(mktemp -d)"
    trap 'rm -rf "$tmp"' EXIT
    archive="$tmp/gcc-$version-psx.tar.gz"

    curl -fL "https://github.com/decompals/old-gcc/releases/download/0.17/gcc-$version-psx.tar.gz" -o "$archive"
    echo "$sha256  $archive" | sha256sum -c -

    rm -rf "$dest"
    mkdir -p "$dest"
    tar -xzf "$archive" -C "$dest"
    test -x "$dest/cc1"
)

install_old_gcc 2.8.1 f6f6e883942d4d3289d048236c672e71ed410e546aaae8ff655952f1567e1be0
```

## GCC 2.7.2 PSX

Builds the Sony library's LIBSN objects; the Makefile calls only its `cc1`.
It comes from the same release, so call the function above in the same shell:

```bash
install_old_gcc 2.7.2 500a459b3485e885a8d302cac23c2a4632f3900e03a09153f6190699fd723571
```

## GCC cygnus-2.7.2 pre970318

Builds the Sony library; the Makefile calls only its `cc1`. Install the
precompiled build from `sozud/psy-q-compilers` release `v1.0.0`. The archive
holds one directory per compiler; extract only `gcc-cygnus-2.7.2-pre970318`:

```bash
(
    set -e
    dest="$PWD/tools/toolchain/gcc-cygnus-2.7.2-pre970318"
    tmp="$(mktemp -d)"
    trap 'rm -rf "$tmp"' EXIT
    archive="$tmp/psy-q-gnu-linux-x86_64.tar.gz"

    curl -fL "https://github.com/sozud/psy-q-compilers/releases/download/v1.0.0/psy-q-gnu-linux-x86_64.tar.gz" -o "$archive"
    echo "f97512934167f5e8df9f1b0c5cb371747a54db73b4371a828a86a46857985b0d  $archive" | sha256sum -c -

    tar -xzf "$archive" -C "$tmp" gcc-cygnus-2.7.2-pre970318
    rm -rf "$dest"
    mv "$tmp/gcc-cygnus-2.7.2-pre970318" "$dest"
    test -x "$dest/cc1"
)
```

## Check the compilers

```bash
for dir in gcc-2.8.1-psx gcc-cygnus-2.7.2-pre970318 gcc-2.7.2-psx; do
    tools/toolchain/$dir/cc1 -version </dev/null 2>&1 >/dev/null | head -n 1
done
```

This must print:

```text
GNU C version 2.8.1 (mips-sony-psx) compiled by GNU C version 9.4.0.
GNU C version cygnus-2.7.2-970404 (SonyPSX) compiled by GNU C version 13.3.0.
GNU C version 2.7.2 [AL 1.1, MM 40] Sony Playstation compiled by GNU C version 9.4.0.
```

The `pre970318` build reports `970404`. Do not replace it with the
`gcc-cygnus-2.7.2-970404` directory of the same archive, which is a different
binary.

## Binutils 2.42

The assembler and linker come from two Ubuntu Noble `amd64` packages,
`binutils-mipsel-linux-gnu` 2.42-2ubuntu1cross5 and the `libsframe1`
2.42-4ubuntu2.10 library it loads, extracted inside the repository and not
installed. `archive.ubuntu.com` no longer serves that `libsframe1` build, so
it is downloaded from Launchpad.

```bash
(
    set -e
    dist="$PWD/tools/toolchain/distfiles"
    dest="$PWD/tools/toolchain/binutils-2.42"

    unpack_deb() {
        ar x "$1" --output "$2"
        tar --zstd -xf "$2/data.tar.zst" -C "$2"
        rm -f "$2/data.tar.zst" "$2/control.tar.zst" "$2/debian-binary"
    }

    mkdir -p "$dist"
    curl -fL -o "$dist/binutils-mipsel-linux-gnu_2.42-2ubuntu1cross5_amd64.deb" \
        https://archive.ubuntu.com/ubuntu/pool/universe/b/binutils-mipsen/binutils-mipsel-linux-gnu_2.42-2ubuntu1cross5_amd64.deb
    curl -fL -o "$dist/libsframe1_2.42_amd64.deb" \
        https://launchpad.net/ubuntu/+archive/primary/+files/libsframe1_2.42-4ubuntu2.10_amd64.deb
    sha256sum -c - <<EOF
678275fa6abda0b7fabbc55ff6a09654701a6c2e86794c7a0b6e773e663e49db  $dist/binutils-mipsel-linux-gnu_2.42-2ubuntu1cross5_amd64.deb
72093fb456864db55f1352bfa5e952a94f7abaff64e71dff1fbf001db1984564  $dist/libsframe1_2.42_amd64.deb
EOF

    rm -rf "$dest"
    mkdir -p "$dest/runtime"
    unpack_deb "$dist/binutils-mipsel-linux-gnu_2.42-2ubuntu1cross5_amd64.deb" "$dest"
    # scripts/binutils-env.sh looks for libsframe under runtime/.
    unpack_deb "$dist/libsframe1_2.42_amd64.deb" "$dest/runtime"

    test -x "$dest/usr/bin/mipsel-linux-gnu-as"
    test -x "$dest/usr/bin/mipsel-linux-gnu-ld"
    test -f "$dest/runtime/usr/lib/x86_64-linux-gnu/libsframe.so.1"
)
```

## Use binutils outside Make

The Makefile adds the private binutils to `PATH` and `LD_LIBRARY_PATH` for its
own recipes. To run them from your shell, source the environment script in
each new shell:

```bash
source scripts/binutils-env.sh
mipsel-linux-gnu-as --version
mipsel-linux-gnu-ld --version
mipsel-linux-gnu-objcopy --version
```

Each command must report `(GNU Binutils for Ubuntu) 2.42`. A command that
cannot load its libraries means the script was not sourced in the current
shell.

`make check-toolchain` reports whether all four tools are in place. The next
`make` finds them, skips the downloads and writes its stamp files.
