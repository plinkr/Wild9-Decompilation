# Wild 9 toolchain setup

The game code is compiled with GCC 2.8.1 PSX and the Sony library with the
Cygnus GCC 2.7.2 snapshot `pre970318` (see "Matching" in `README.md`). The
assembler and linker are GNU binutils 2.42. `make toolchain` installs all
three; the steps below do the same by hand. Install both compilers first,
then binutils. The repository does not rebuild GCC from source.

## GCC 2.8.1 PSX

A precompiled PSX build from `decompals/old-gcc`, release `0.17`, archive
`gcc-2.8.1-psx.tar.gz`, SHA-256
`f6f6e883942d4d3289d048236c672e71ed410e546aaae8ff655952f1567e1be0`.
Run from the repository root:

```bash
set -e

URL="https://github.com/decompals/old-gcc/releases/download/0.17/gcc-2.8.1-psx.tar.gz"
SHA256=f6f6e883942d4d3289d048236c672e71ed410e546aaae8ff655952f1567e1be0
TMP_DIR="$(mktemp -d)"
ARCHIVE="$TMP_DIR/gcc-2.8.1-psx.tar.gz"
DEST="$(pwd)/tools/toolchain/gcc-2.8.1-psx"

trap 'rm -rf "$TMP_DIR"' EXIT

curl -fL "$URL" -o "$ARCHIVE"
echo "$SHA256  $ARCHIVE" | sha256sum -c -

rm -rf "$DEST"
mkdir -p "$DEST"
# The archive holds the binaries at its top level.
tar -xzf "$ARCHIVE" -C "$DEST"
test -x "$DEST/cc1"
```

## GCC cygnus-2.7.2 pre970318

A precompiled x86_64 Linux build from `sozud/psy-q-compilers`, release
`v1.0.0`, archive `psy-q-gnu-linux-x86_64.tar.gz`, SHA-256
`f97512934167f5e8df9f1b0c5cb371747a54db73b4371a828a86a46857985b0d`. The
archive holds several compilers, one directory each; only
`gcc-cygnus-2.7.2-pre970318` is used. Run from the repository root:

```bash
set -e

URL="https://github.com/sozud/psy-q-compilers/releases/download/v1.0.0/psy-q-gnu-linux-x86_64.tar.gz"
SHA256=f97512934167f5e8df9f1b0c5cb371747a54db73b4371a828a86a46857985b0d
TMP_DIR="$(mktemp -d)"
ARCHIVE="$TMP_DIR/psy-q-gnu-linux-x86_64.tar.gz"
DEST="$(pwd)/tools/toolchain/gcc-cygnus-2.7.2-pre970318"

trap 'rm -rf "$TMP_DIR"' EXIT

curl -fL "$URL" -o "$ARCHIVE"
echo "$SHA256  $ARCHIVE" | sha256sum -c -

tar -xzf "$ARCHIVE" -C "$TMP_DIR" gcc-cygnus-2.7.2-pre970318
rm -rf "$DEST"
mv "$TMP_DIR/gcc-cygnus-2.7.2-pre970318" "$DEST"
test -x "$DEST/cc1"
```

## Verify the compilers

```bash
timeout 2s tools/toolchain/gcc-2.8.1-psx/cc1 -version
timeout 2s tools/toolchain/gcc-cygnus-2.7.2-pre970318/cc1 -version </dev/null
```

The timeout is intentional: these historical builds can print their version
and then wait for input. The first lines should begin with:

```text
GNU C version 2.8.1 (mips-sony-psx) compiled by GNU C version 9.4.0.
GNU C version cygnus-2.7.2-970404 (SonyPSX) compiled by GNU C version 13.3.0.
```

The snapshot reports `970404` although it is the `pre970318` build of that
release; its binary differs from the `gcc-cygnus-2.7.2-970404` one in the
same archive.

The matching pipeline invokes the GCC 2.8.1 driver at
`tools/toolchain/gcc-2.8.1-psx/gcc` and the snapshot's
`tools/toolchain/gcc-cygnus-2.7.2-pre970318/cc1` directly, on input already
preprocessed by the GCC 2.8.1 `cpp`.

## Binutils 2.42 setup

This section covers the private GNU binutils installation required by the
project.

The project uses the Ubuntu Noble `amd64` package
`binutils-mipsel-linux-gnu_2.42-2ubuntu1cross5_amd64.deb`. It is extracted
inside the repository instead of being installed into the host system. This
is useful on Manjaro and Arch Linux systems where the available binutils or
runtime libraries do not have the required versions.

## Requirements

Install these host utilities with the package manager for your system:

- `curl`
- `ar` (provided by GNU binutils)
- `tar` with zstd support

The packages below are Ubuntu `amd64` packages. The setup therefore requires
an x86_64 Linux host.

## Download the packages

Run these commands from the repository root. The binutils URL is an Ubuntu
archive mirror path listed on the Ubuntu package download page. The mirror
can be changed if necessary, but the package version and filename must stay
the same.

```bash
mkdir -p tools/toolchain/distfiles

curl -L --fail \
  -o tools/toolchain/distfiles/binutils-mipsel-linux-gnu_2.42-2ubuntu1cross5_amd64.deb \
  https://archive.ubuntu.com/ubuntu/pool/universe/b/binutils-mipsen/binutils-mipsel-linux-gnu_2.42-2ubuntu1cross5_amd64.deb

curl -L --fail \
  -o tools/toolchain/distfiles/libsframe1_2.42_amd64.deb \
  https://archive.ubuntu.com/ubuntu/pool/main/b/binutils/libsframe1_2.42-4ubuntu2.10_amd64.deb
```

The expected package versions are:

```text
binutils-mipsel-linux-gnu 2.42-2ubuntu1cross5
libsframe1 2.42-4ubuntu2.10
```

The first package is available from the Ubuntu package page:

```text
https://packages.ubuntu.com/noble/amd64/binutils-mipsel-linux-gnu/download
```

## Extract binutils

Do not install either package with the system package manager. Extract both
packages into the repository-local toolchain directory:

```bash
rm -rf tools/toolchain/binutils-2.42
mkdir -p tools/toolchain/binutils-2.42

ar x \
  tools/toolchain/distfiles/binutils-mipsel-linux-gnu_2.42-2ubuntu1cross5_amd64.deb \
  --output tools/toolchain/binutils-2.42

tar --zstd \
  -xf tools/toolchain/binutils-2.42/data.tar.zst \
  -C tools/toolchain/binutils-2.42
```

Extract `libsframe1` into the runtime directory used by the environment
script:

```bash
mkdir -p tools/toolchain/binutils-2.42/runtime

ar x \
  tools/toolchain/distfiles/libsframe1_2.42_amd64.deb \
  --output tools/toolchain/binutils-2.42/runtime

tar --zstd \
  -xf tools/toolchain/binutils-2.42/runtime/data.tar.zst \
  -C tools/toolchain/binutils-2.42/runtime
```

After extraction, the important paths are:

```text
tools/toolchain/binutils-2.42/usr/bin/mipsel-linux-gnu-as
tools/toolchain/binutils-2.42/usr/bin/mipsel-linux-gnu-ld
tools/toolchain/binutils-2.42/usr/bin/mipsel-linux-gnu-objcopy
tools/toolchain/binutils-2.42/usr/lib/x86_64-linux-gnu/
tools/toolchain/binutils-2.42/runtime/usr/lib/x86_64-linux-gnu/libsframe.so.1
```

## Load the project environment

Before building or running matching scripts, source the environment script
from the repository root:

```bash
source scripts/binutils-env.sh
```

The script prepends the private binutils directory to `PATH` and adds both
private library directories to `LD_LIBRARY_PATH`. This ensures that the
project uses binutils 2.42 and the matching `libsframe.so.1` instead of host
versions.

Verify the selected tools:

```bash
mipsel-linux-gnu-as --version
mipsel-linux-gnu-ld --version
mipsel-linux-gnu-objcopy --version
```

Each command must report GNU binutils version 2.42. If a command cannot load
its libraries, source `scripts/binutils-env.sh` again in the current shell
after completing the extraction.

The environment is shell-local. Run `source scripts/binutils-env.sh` again
whenever a new shell is opened.
