SHELL := /usr/bin/env bash

PYTHON ?= python3
VENV ?= .venv
PY := $(VENV)/bin/python
PIP := $(PY) -m pip

ROOT := $(CURDIR)
SELF_MAKEFILE := $(firstword $(MAKEFILE_LIST))

TARGET := iso/us/SLUS_004.25

CONFIG_DIR := config/slus_004.25
CONFIG := $(CONFIG_DIR)/splat.yaml

SYMBOLS := symbols/slus_004.25.txt
RELOCS := symbols/slus_004.25.relocs.txt
DATA_ALIASES := config/data_aliases.txt

BUILD := build
ASM_BUILD := $(BUILD)/asm
DATA_BUILD := $(ASM_BUILD)/data
SRC_BUILD := $(BUILD)/src
FUNCTION_BUILD := $(BUILD)/functions

ELF := $(BUILD)/slus_004.25.elf
BIN := $(BUILD)/SLUS_004.25

ORIGINAL_ELF := $(BUILD)/slus_004.25.original.elf
ORIGINAL_BIN := $(BUILD)/SLUS_004.25.original
ORIGINAL_LD_SCRIPT := $(BUILD)/slus_004.25.original.ld

UNDEF_FUNCS := undefined_funcs_auto.txt
UNDEF_SYMS := undefined_syms_auto.txt
# scripts/layout.py reads it to choose the toolchain of a library function.
SDK_OBJECTS := config/sdk_objects.txt

HEADER_SRC := asm/header.s
MAIN_ASM_SRC := asm/800.s
NONMATCH_DIR := asm/nonmatchings/main
MAIN_ASM_INCLUDES := $(wildcard $(NONMATCH_DIR)/*.s)
DATA_SRCS := $(wildcard asm/data/*.s)

HEADER_OBJ := $(ASM_BUILD)/header.o
HEADER_SYMS := $(ASM_BUILD)/header_syms.ld
MAIN_ASM_OBJ := $(ASM_BUILD)/800.o
DATA_OBJS := $(patsubst asm/data/%.s,$(DATA_BUILD)/%.o,$(DATA_SRCS))

MAIN_C := src/main.c
# Every C object depends on every header. Per-file dependencies would save
# little: nearly every function includes decomp.h.
HEADERS := $(wildcard include/*.h include/psyq/*.h)
MAIN_C_DEPS := $(MAIN_C) $(wildcard src/functions/*.c) $(HEADERS)

# Translation units (UNITS, below): src/game/ and src/sdk/<library>/, in C or,
# for the handwritten code, in assembly. Those whose function files are retired
# have an INCLUDE_UNIT line in src/main.c in place of their functions.
UNIT_BUILD := $(BUILD)/units
UNIT_SRCS := $(wildcard src/game/*.c src/sdk/*/*.c)
ASM_UNIT_SRCS := src/header.s $(wildcard src/game/*.s src/sdk/*/*.s)
RETIRED_UNITS := $(shell sed -n 's|^INCLUDE_UNIT("\([A-Za-z0-9_/]*\)");$$|\1|p' $(MAIN_C))
RETIRED_UNIT_OBJS := $(patsubst %,$(UNIT_BUILD)/%.o,$(RETIRED_UNITS))

MAIN_I := $(SRC_BUILD)/main.i
MAIN_GCC_S := $(SRC_BUILD)/main.gcc.s
MAIN_MASPSX_S := $(SRC_BUILD)/main.s
MAIN_O := $(SRC_BUILD)/main.o

FUNCTION ?=
FUNCTION_C := src/functions/$(FUNCTION).c
FUNCTION_SRC_DIR := src/functions
PROTOTYPE_HEADERS := include/functions.h include/frame.h include/lines.h include/main.h include/tiles.h include/level.h include/physics.h include/path.h include/world.h include/cd.h include/music.h include/heap.h include/rng.h include/cdd.h include/vram.h include/camera.h include/anim.h include/collision_box.h include/text.h include/sprite_table.h include/sprite.h include/particle.h include/solid.h include/actor.h include/collision.h include/entity_event.h include/script_native.h include/script.h include/ride.h include/entity_script.h include/trigger.h include/beam_trail.h include/entity_point.h include/sound.h include/particle_fx.h include/hud.h include/results.h include/script_globals.h include/prof.h include/card.h include/movie.h
FUNCTION_BIN := $(FUNCTION_BUILD)/$(FUNCTION).bin

# Below 2.70 maspsx only uses $gp for offset 0 of a small common, as the ROM
# does (g_RideViewOrigin is read by $gp, its other elements by lui).
ASPSX_VERSION := 2.67
SMALL_DATA_LIMIT := 8

SPLAT_STAMP := $(BUILD)/.splat.stamp
SPLIT_STAMP := $(BUILD)/.split-functions.stamp

# GCC 2.8.1 PSX builds the game, GCC cygnus-2.7.2 pre970318 the Sony library
# and GCC 2.7.2 PSX its LIBSN objects; all three and binutils 2.42 are
# extracted in-tree.
TOOLCHAIN_DIR := tools/toolchain
GCC_DIR       := $(TOOLCHAIN_DIR)/gcc-2.8.1-psx
SDK_GCC_DIR   := $(TOOLCHAIN_DIR)/gcc-cygnus-2.7.2-pre970318
LIBSN_GCC_DIR := $(TOOLCHAIN_DIR)/gcc-2.7.2-psx
BINUTILS_DIR  := $(TOOLCHAIN_DIR)/binutils-2.42

GCC_STAMP       := $(TOOLCHAIN_DIR)/.gcc-2.8.1-psx.stamp
SDK_GCC_STAMP   := $(TOOLCHAIN_DIR)/.gcc-cygnus-2.7.2-pre970318.stamp
LIBSN_GCC_STAMP := $(TOOLCHAIN_DIR)/.gcc-2.7.2-psx.stamp
BINUTILS_STAMP  := $(TOOLCHAIN_DIR)/.binutils-2.42.stamp
TOOLCHAIN_STAMPS := $(GCC_STAMP) $(SDK_GCC_STAMP) $(LIBSN_GCC_STAMP) $(BINUTILS_STAMP)

BINUTILS_USR_BIN := $(CURDIR)/$(BINUTILS_DIR)/usr/bin
BINUTILS_USR_LIB := $(CURDIR)/$(BINUTILS_DIR)/usr/lib/x86_64-linux-gnu
BINUTILS_RT_LIB  := $(CURDIR)/$(BINUTILS_DIR)/runtime/usr/lib/x86_64-linux-gnu

# Make the private binutils visible to every recipe, so the build works even
# when scripts/binutils-env.sh has not been sourced in the current shell.
export PATH := $(BINUTILS_USR_BIN):$(PATH)
export LD_LIBRARY_PATH := $(BINUTILS_USR_LIB):$(BINUTILS_RT_LIB):$(LD_LIBRARY_PATH)

CC := $(GCC_DIR)/gcc
SDK_CC1 := $(SDK_GCC_DIR)/cc1
LIBSN_CC1 := $(LIBSN_GCC_DIR)/cc1
CPP := $(GCC_DIR)/cpp

AS := mipsel-linux-gnu-as
LD := mipsel-linux-gnu-ld
OBJCOPY := mipsel-linux-gnu-objcopy
CLANG_FORMAT ?= clang-format
NM := mipsel-linux-gnu-nm

ASFLAGS := \
	-EL \
	-march=r3000 \
	-mtune=r3000 \
	-no-pad-sections \
	-O1 \
	-G0 \
	-Iinclude

# The Sony library functions keep their names (memcpy, strcpy, ...); without
# -fno-builtin GCC could expand or fold calls the original makes.
CCFLAGS := \
	-g0 \
	-O2 \
	-G$(SMALL_DATA_LIMIT) \
	-fno-builtin \
	-B$(GCC_DIR)/

FUNCTION_CCFLAGS := \
	-g0 \
	-O2 \
	-G$(SMALL_DATA_LIMIT) \
	-fno-builtin \
	-B$(GCC_DIR)/

# The Sony library (scripts/layout.py) was built with a Cygnus GCC 2.7.2
# snapshot of March 1997 and no small data, and assembled by a GNU as that
# schedules delay slots itself (reorder mode), not by ASPSX. Only its cc1 is
# installed: the input is already preprocessed. That as pads each section of an
# object to 16 bytes, which is the padding between the library's objects.
SDK_CC1FLAGS := \
	-quiet \
	-O2 \
	-G0 \
	-fno-builtin

SDK_ASFLAGS := \
	-EL \
	-march=r3000 \
	-mtune=r3000 \
	-O2 \
	-G0 \
	-Iinclude

# LIBSN (SN Systems' library, scripts/layout.py) was built like a game: the
# stock GCC 2.7.2 cc1 with no small data, then ASPSX (maspsx) and the game's
# assembler flags. Only its cc1 is called, on preprocessed input.
LIBSN_CC1FLAGS := \
	-quiet \
	-O2 \
	-G0 \
	-fno-builtin

LIBSN_SMALL_DATA_LIMIT := 0

# Prints `game`, `sdk` or `libsn`: which toolchain builds a function.
function_toolchain = $$($(PY) scripts/layout.py toolchain $(1))

# Flags a function declares with a `// CFLAGS: <flag>` line in its own C file,
# so the declaration cannot go stale when the file is renamed or removed. Only
# the per function build applies them (make match, build, verify, relink);
# src/main.c (make c) and the units of UNITS compile whole and ignore them.
# Add a flag here only once a function proves it needs one (README.md,
# "Per-function compiler flags").
FUNCTION_CFLAGS_ALLOWED :=

function_cflags = $(shell sed -n 's|^//[[:space:]]*CFLAGS:[[:space:]]*||p' "$(FUNCTION_SRC_DIR)/$(1).c" 2>/dev/null)

CPPFLAGS := \
	-P \
	-Iinclude

ORIGINAL_LDFLAGS := \
	-EL \
	-nostdlib \
	--no-check-sections \
	-T $(ORIGINAL_LD_SCRIPT) \
	-T $(UNDEF_SYMS) \
	-T $(UNDEF_FUNCS) \
	-T $(HEADER_SYMS) \
	-Map $(BUILD)/slus_004.25.original.map

.PHONY: \
	all \
	help \
	venv \
	install \
	tools \
	toolchain \
	check-toolchain \
	versions \
	info \
	fingerprint \
	verify-input \
	create-config \
	split \
	split-functions \
	prepare \
	generate-includes \
	asm \
	c \
	match \
	match-unit \
	check-prototypes \
	validate \
	promote \
	format \
	original-verify \
	link \
	build \
	verify \
	relink \
	shift-test \
	clean \
	distclean \
	sort-declarations \
	objdiff-targets \
	objdiff-targets-after-split \
	objdiff-base \
	objdiff-config \
	objdiff-report

.DEFAULT_GOAL := all

# Splat outputs and per-function .s files are used through $(wildcard) below,
# which is evaluated at parse time. When either is missing, run prepare first
# and re-invoke make so a fresh parse sees the generated files.
ifeq ($(SPLAT_BOOTSTRAPPED),)
ifneq ($(and $(wildcard $(SPLAT_STAMP)),$(wildcard $(SPLIT_STAMP))),)
all: $(TOOLCHAIN_STAMPS) build
else
all: $(TOOLCHAIN_STAMPS)
	@$(MAKE) --no-print-directory prepare
	@$(MAKE) --no-print-directory SPLAT_BOOTSTRAPPED=1 all
endif
else
all: $(TOOLCHAIN_STAMPS) build
endif

help:
	@printf '%s\n' \
		'make venv              Create the local Python virtual environment' \
		'make install           Install pinned Python dependencies' \
		'make tools             Initialize the Git submodules' \
		'make toolchain         Install GCC 2.8.1 PSX, GCC pre970318, GCC 2.7.2 PSX and binutils 2.42 in-tree' \
		'make check-toolchain   Report whether the in-tree toolchain is present' \
		'make versions          Print Python/splat/spimdisasm versions' \
		'make info              Inspect SLUS_004.25 and print PS-X EXE header fields' \
		'make fingerprint       Record SHA-1/SHA-256 of the local executable' \
		'make verify-input      Verify that the local SLUS_004.25 exists' \
		'make create-config     Generate and normalize the initial Splat config' \
		'make split             Run Splat and regenerate per-function ASM' \
		'make split-functions   Regenerate asm/nonmatchings/main/ from asm/800.s' \
		'make prepare           Generate Splat and split outputs when needed' \
		'make generate-includes Regenerate src/main.c INCLUDE_ASM stubs' \
		'make asm               Assemble header/800/data objects' \
		'make c                 Build src/main.c -> main.o' \
		'make format            Format C/H files and add the AGPL SPDX header' \
		'make match FUNCTION=func_XXXXXXXX  Build and compare one function' \
		'make match-unit UNIT=game/pad      Link one translation unit in its ROM range and compare it (no UNIT: all)' \
		'make check-prototypes  Verify header prototypes against C definitions' \
		'make validate          Check function files and units against the source policy (FUNCTION= or UNIT= for one)' \
		'make promote FUNCTION=func_XXXXXXXX Replace matching ASM with C' \
		'make original-verify   Build the all-assembly reference and compare it' \
		'make link              Copy the all-assembly reference ELF to build/slus_004.25.elf' \
		'make build             Patch every C function over the all-assembly image (build/SLUS_004.25)' \
		'make verify            Compare build/SLUS_004.25 with the original' \
		'make relink            Link the executable from the translation units and compare the image' \
		'  UNITS="..."          Translation units to link (default: all; the rest comes from the disassembly)' \
		'make shift-test        Relink with padding (SHIFT_AT, SHIFT_BYTES) and check it moved' \
		'make sort-declarations Sort declarations in functions.h and globals.h' \
		'make objdiff-config    Build the objdiff objects and write objdiff.json' \
		'make objdiff-report    Write .decomp/report.json (needs objdiff-cli)' \
		'make clean             Remove generated build files' \
		'make distclean         Remove generated build files and the virtualenv'

venv:
	@test -x "$(PY)" || "$(PYTHON)" -m venv "$(VENV)"

install: venv
	$(PIP) install --upgrade pip
	$(PIP) install -r requirements.txt

tools:
	git submodule update --init --recursive

# Precompiled GCC PSX builds from decompals/old-gcc release 0.17, whose
# archives hold the binaries at their top level.
# $(call install_old_gcc,version,dir,sha256)
define install_old_gcc
	@set -e; \
	if [ -x "$(2)/cc1" ] && [ -x "$(2)/gcc" ]; then \
		echo "GCC $(1) PSX already installed at $(2); skipping download."; \
		touch "$@"; \
		exit 0; \
	fi; \
	mkdir -p "$(TOOLCHAIN_DIR)"; \
	URL="https://github.com/decompals/old-gcc/releases/download/0.17/gcc-$(1)-psx.tar.gz"; \
	TMP_DIR="$$(mktemp -d)"; \
	ARCHIVE="$$TMP_DIR/gcc-$(1)-psx.tar.gz"; \
	trap 'rm -rf "$$TMP_DIR"' EXIT; \
	echo "== Installing GCC $(1) PSX =="; \
	curl -fL "$$URL" -o "$$ARCHIVE"; \
	echo "$(3)  $$ARCHIVE" | sha256sum -c -; \
	rm -rf "$(2)"; \
	mkdir -p "$(2)"; \
	tar -xzf "$$ARCHIVE" -C "$(2)"; \
	test -x "$(2)/cc1"; \
	echo "GCC $(1) PSX installed at $(2)"; \
	touch "$@"
endef

$(GCC_STAMP):
	$(call install_old_gcc,2.8.1,$(GCC_DIR),f6f6e883942d4d3289d048236c672e71ed410e546aaae8ff655952f1567e1be0)

$(LIBSN_GCC_STAMP):
	$(call install_old_gcc,2.7.2,$(LIBSN_GCC_DIR),500a459b3485e885a8d302cac23c2a4632f3900e03a09153f6190699fd723571)

# The Sony library compiler comes from sozud/psy-q-compilers release v1.0.0,
# whose archive holds one directory per compiler; only this one is kept.
SDK_GCC_ARCHIVE := psy-q-gnu-linux-x86_64.tar.gz
SDK_GCC_URL     := https://github.com/sozud/psy-q-compilers/releases/download/v1.0.0/$(SDK_GCC_ARCHIVE)
SDK_GCC_SHA256  := f97512934167f5e8df9f1b0c5cb371747a54db73b4371a828a86a46857985b0d

$(SDK_GCC_STAMP):
	@set -e; \
	if [ -x "$(SDK_CC1)" ]; then \
		echo "GCC cygnus-2.7.2 pre970318 already installed at $(SDK_GCC_DIR); skipping download."; \
		touch "$@"; \
		exit 0; \
	fi; \
	mkdir -p "$(TOOLCHAIN_DIR)"; \
	TMP_DIR="$$(mktemp -d)"; \
	ARCHIVE="$$TMP_DIR/$(SDK_GCC_ARCHIVE)"; \
	trap 'rm -rf "$$TMP_DIR"' EXIT; \
	echo "== Installing GCC cygnus-2.7.2 pre970318 =="; \
	curl -fL "$(SDK_GCC_URL)" -o "$$ARCHIVE"; \
	echo "$(SDK_GCC_SHA256)  $$ARCHIVE" | sha256sum -c -; \
	tar -xzf "$$ARCHIVE" -C "$$TMP_DIR" gcc-cygnus-2.7.2-pre970318; \
	rm -rf "$(SDK_GCC_DIR)"; \
	mv "$$TMP_DIR/gcc-cygnus-2.7.2-pre970318" "$(SDK_GCC_DIR)"; \
	test -x "$(SDK_CC1)"; \
	echo "GCC cygnus-2.7.2 pre970318 installed at $(SDK_GCC_DIR)"; \
	touch "$@"

# binutils 2.42 from the Ubuntu Noble amd64 packages, extracted in-tree.
# libsframe1 comes from Launchpad: archive.ubuntu.com removes a build once a
# newer one supersedes it.
BINUTILS_DEB_URL     := https://archive.ubuntu.com/ubuntu/pool/universe/b/binutils-mipsen/binutils-mipsel-linux-gnu_2.42-2ubuntu1cross5_amd64.deb
BINUTILS_DEB_SHA256  := 678275fa6abda0b7fabbc55ff6a09654701a6c2e86794c7a0b6e773e663e49db
LIBSFRAME_DEB_URL    := https://launchpad.net/ubuntu/+archive/primary/+files/libsframe1_2.42-4ubuntu2.10_amd64.deb
LIBSFRAME_DEB_SHA256 := 72093fb456864db55f1352bfa5e952a94f7abaff64e71dff1fbf001db1984564

$(BINUTILS_STAMP):
	@set -e; \
	if [ -x "$(BINUTILS_DIR)/usr/bin/mipsel-linux-gnu-as" ] \
	   && [ -x "$(BINUTILS_DIR)/usr/bin/mipsel-linux-gnu-ld" ] \
	   && [ -f "$(BINUTILS_DIR)/runtime/usr/lib/x86_64-linux-gnu/libsframe.so.1" ]; then \
		echo "binutils 2.42 already installed at $(BINUTILS_DIR); skipping download."; \
		touch "$@"; \
		exit 0; \
	fi; \
	mkdir -p "$(TOOLCHAIN_DIR)/distfiles"; \
	BINUTILS_DEB="$(CURDIR)/$(TOOLCHAIN_DIR)/distfiles/binutils-mipsel-linux-gnu_2.42-2ubuntu1cross5_amd64.deb"; \
	LIBSFRAME_DEB="$(CURDIR)/$(TOOLCHAIN_DIR)/distfiles/libsframe1_2.42_amd64.deb"; \
	echo "== Installing binutils 2.42 =="; \
	curl -L --fail -o "$$BINUTILS_DEB" "$(BINUTILS_DEB_URL)"; \
	echo "$(BINUTILS_DEB_SHA256)  $$BINUTILS_DEB" | sha256sum -c -; \
	curl -L --fail -o "$$LIBSFRAME_DEB" "$(LIBSFRAME_DEB_URL)"; \
	echo "$(LIBSFRAME_DEB_SHA256)  $$LIBSFRAME_DEB" | sha256sum -c -; \
	rm -rf "$(BINUTILS_DIR)"; \
	mkdir -p "$(BINUTILS_DIR)"; \
	( cd "$(BINUTILS_DIR)" && ar x "$$BINUTILS_DEB" ); \
	tar --zstd -xf "$(BINUTILS_DIR)/data.tar.zst" -C "$(BINUTILS_DIR)"; \
	rm -f "$(BINUTILS_DIR)/data.tar.zst" "$(BINUTILS_DIR)/control.tar.zst" "$(BINUTILS_DIR)/debian-binary"; \
	mkdir -p "$(BINUTILS_DIR)/runtime"; \
	( cd "$(BINUTILS_DIR)/runtime" && ar x "$$LIBSFRAME_DEB" ); \
	tar --zstd -xf "$(BINUTILS_DIR)/runtime/data.tar.zst" -C "$(BINUTILS_DIR)/runtime"; \
	rm -f "$(BINUTILS_DIR)/runtime/data.tar.zst" "$(BINUTILS_DIR)/runtime/control.tar.zst" "$(BINUTILS_DIR)/runtime/debian-binary"; \
	test -x "$(BINUTILS_DIR)/usr/bin/mipsel-linux-gnu-as"; \
	test -x "$(BINUTILS_DIR)/usr/bin/mipsel-linux-gnu-ld"; \
	test -f "$(BINUTILS_DIR)/runtime/usr/lib/x86_64-linux-gnu/libsframe.so.1"; \
	echo "binutils 2.42 installed at $(BINUTILS_DIR)"; \
	touch "$@"

toolchain: $(TOOLCHAIN_STAMPS)

check-toolchain:
	@echo "== Toolchain status =="
	@if [ -x "$(GCC_DIR)/cc1" ] && [ -x "$(GCC_DIR)/gcc" ]; then \
		echo "  GCC 2.8.1 PSX   : present  ($(GCC_DIR))"; \
	else \
		echo "  GCC 2.8.1 PSX   : missing"; \
	fi
	@if [ -x "$(SDK_CC1)" ]; then \
		echo "  GCC pre970318   : present  ($(SDK_GCC_DIR))"; \
	else \
		echo "  GCC pre970318   : missing"; \
	fi
	@if [ -x "$(LIBSN_CC1)" ]; then \
		echo "  GCC 2.7.2 PSX   : present  ($(LIBSN_GCC_DIR))"; \
	else \
		echo "  GCC 2.7.2 PSX   : missing"; \
	fi
	@if [ -x "$(BINUTILS_DIR)/usr/bin/mipsel-linux-gnu-as" ] \
	   && [ -x "$(BINUTILS_DIR)/usr/bin/mipsel-linux-gnu-ld" ]; then \
		echo "  binutils 2.42   : present  ($(BINUTILS_DIR))"; \
	else \
		echo "  binutils 2.42   : missing"; \
	fi
	@for stamp in $(TOOLCHAIN_STAMPS); do \
		if [ -f "$$stamp" ]; then \
			echo "  stamp present   : $$stamp"; \
		else \
			echo "  stamp absent    : $$stamp"; \
		fi; \
	done

versions: install
	$(PY) --version
	$(PY) -c 'import splat, spimdisasm; print("splat:", splat.__version__); print("spimdisasm:", spimdisasm.__version__)'

verify-input:
	@test -f "$(TARGET)" || { \
		echo "Missing $(TARGET)" >&2; \
		echo "Put your extracted Wild 9 SLUS_004.25 under $(TARGET)." >&2; \
		exit 1; \
	}

info: verify-input
	$(PY) scripts/inspect_psx_exe.py "$(TARGET)"

fingerprint: verify-input
	@mkdir -p "$(CONFIG_DIR)"
	@sha1sum "$(TARGET)" | cut -d" " -f1 > "$(CONFIG_DIR)/SLUS_004.25.sha1"
	@sha256sum "$(TARGET)" | cut -d" " -f1 > "$(CONFIG_DIR)/SLUS_004.25.sha256"
	@echo "Wrote $(CONFIG_DIR)/SLUS_004.25.sha1"
	@echo "Wrote $(CONFIG_DIR)/SLUS_004.25.sha256"

create-config: verify-input install
	@set -e; \
	mkdir -p "$(ROOT)/build"; \
	tmpdir="$$(mktemp -d "$(ROOT)/build/splat-config.XXXXXX")"; \
	trap 'rm -rf "$$tmpdir"' EXIT; \
	(cd "$$tmpdir" && "$(ROOT)/$(PY)" -m splat create_config "$(ROOT)/$(TARGET)"); \
	generated="$$(find "$$tmpdir" -maxdepth 1 -name '*.yaml' -print -quit)"; \
	test -n "$$generated"; \
	mkdir -p "$(CONFIG_DIR)" symbols; \
	cp "$$generated" "$(CONFIG)"; \
	if [ -f "$$tmpdir/symbol_addrs.txt" ]; then cp "$$tmpdir/symbol_addrs.txt" "$(SYMBOLS)"; fi; \
	if [ -f "$$tmpdir/reloc_addrs.txt" ]; then cp "$$tmpdir/reloc_addrs.txt" "$(RELOCS)"; fi; \
	"$(PY)" scripts/normalize_splat_config.py "$(CONFIG)" "$(CONFIG)" "$(SYMBOLS)" "$(RELOCS)" "$(TARGET)"; \
	echo; \
	echo "Review $(CONFIG), $(SYMBOLS), and $(RELOCS) before committing."

# splat's linker script aligns the end of 800.o's .text to 16 bytes; the ROM's
# data follows the code at 0x80068378, so the recipe removes that ALIGN.
# splat writes its own include/include_asm.h; the repository's is kept. A
# change of the symbols file (a rename) splits again.
$(SPLAT_STAMP): $(CONFIG) $(SYMBOLS) | verify-input
	@test -x "$(PY)" || { \
		echo "Missing Python environment: $(PY)" >&2; \
		echo "Run 'make install' first." >&2; \
		exit 1; \
	}
	@mkdir -p "$(BUILD)"
	@cp include/include_asm.h "$(BUILD)/include_asm.h.keep"
	$(PY) -m splat split "$(CONFIG)"
	@cp "$(BUILD)/include_asm.h.keep" include/include_asm.h
	@perl -0pi -e \
		's{(build/asm/800\.o\(\.text\);\n)[[:space:]]*\. = ALIGN\(\., 16\);\n}{$$1}' \
		linker/slus_004.25.ld
	cp "linker/slus_004.25.ld" "$(ORIGINAL_LD_SCRIPT)"
	@touch "$@"

$(ORIGINAL_LD_SCRIPT): $(SPLAT_STAMP)

# asm/800.s and asm/header.s are side effects of $(SPLAT_STAMP); the recipe
# only fails loudly when someone deletes the .s but keeps the stamp.
$(HEADER_SRC) $(MAIN_ASM_SRC): $(SPLAT_STAMP)
	@test -f "$@" || { \
		echo "Missing $@; run 'make clean && make' to regenerate." >&2; \
		exit 1; \
	}

$(SPLIT_STAMP): $(MAIN_ASM_SRC) $(DATA_SRCS) $(UNDEF_SYMS) scripts/split_800_functions.py scripts/layout.py
	@mkdir -p "$(BUILD)"
	@rm -rf "$(NONMATCH_DIR)"
	$(PY) scripts/split_800_functions.py "$(MAIN_ASM_SRC)" "$(NONMATCH_DIR)" \
		--data $(DATA_SRCS) --symbols "$(UNDEF_SYMS)"
	@touch "$@"

# Same side-effect pattern as above, for the per-function .s files.
$(NONMATCH_DIR)/%.s: $(SPLIT_STAMP)
	@test -f "$@" || { \
		echo "Missing $@; run 'make split-functions' to regenerate." >&2; \
		exit 1; \
	}

prepare: $(SPLAT_STAMP) $(SPLIT_STAMP)

split: verify-input install $(CONFIG)
	@$(MAKE) --no-print-directory prepare

split-functions: $(SPLIT_STAMP)

# main.c is hand-maintained after promotion, so this is opt-in only.
generate-includes: $(MAIN_ASM_SRC) scripts/generate_include_asm.py
	$(PY) scripts/generate_include_asm.py "$(MAIN_ASM_SRC)" "$(MAIN_C)"

# The header's initial PC and .text size are symbols
# (scripts/prepare_header.py); the original link takes splat's size.
$(HEADER_OBJ): $(HEADER_SRC) $(SPLAT_STAMP) scripts/prepare_header.py | $(TOOLCHAIN_STAMPS)
	@mkdir -p "$(dir $@)"
	$(PY) scripts/prepare_header.py "$<" "$(ASM_BUILD)/header.s" \
		--symbols-out "$(HEADER_SYMS)"
	$(AS) $(ASFLAGS) "$(ASM_BUILD)/header.s" -o "$@"

$(HEADER_SYMS): $(HEADER_OBJ)

$(MAIN_ASM_OBJ): $(MAIN_ASM_SRC) $(SPLAT_STAMP) | $(TOOLCHAIN_STAMPS)
	@mkdir -p "$(dir $@)"
	$(AS) $(ASFLAGS) "$<" -o "$@"

$(DATA_BUILD)/%.o: asm/data/%.s $(SPLAT_STAMP) | $(TOOLCHAIN_STAMPS)
	@mkdir -p "$(dir $@)"
	$(AS) $(ASFLAGS) "$<" -o "$@"

asm: $(HEADER_OBJ) $(MAIN_ASM_OBJ) $(DATA_OBJS)

$(MAIN_I): $(MAIN_C_DEPS) | $(TOOLCHAIN_STAMPS)
	@mkdir -p "$(dir $@)"
	$(CPP) $(CPPFLAGS) "$(MAIN_C)" -o "$@"

$(MAIN_GCC_S): $(MAIN_I) | $(TOOLCHAIN_STAMPS)
	@mkdir -p "$(dir $@)"
	$(CC) $(CCFLAGS) -S "$<" -o "$@"

$(MAIN_MASPSX_S): \
	$(MAIN_GCC_S) \
	$(MAIN_ASM_INCLUDES) \
	$(SPLIT_STAMP) \
	scripts/prepare_function_asm.py \
	scripts/data_symbols.py \
	| $(TOOLCHAIN_STAMPS)
	@mkdir -p "$(dir $@)"
	$(PY) scripts/prepare_function_asm.py \
		--gcc-asm "$<" \
		--output "$@" \
		--maspsx "$(ROOT)/tools/maspsx/maspsx.py" \
		--aspsx-version "$(ASPSX_VERSION)" \
		--small-data-limit "$(SMALL_DATA_LIMIT)" \
		--expand-div

$(MAIN_O): $(MAIN_MASPSX_S) | $(TOOLCHAIN_STAMPS)
	@mkdir -p "$(dir $@)"
	$(AS) $(ASFLAGS) "$<" -o "$@"

c: $(MAIN_O)

$(FUNCTION_BUILD)/%.i: src/functions/%.c $(HEADERS) | $(TOOLCHAIN_STAMPS)
	@mkdir -p "$(dir $@)"
	$(CPP) $(CPPFLAGS) "$<" -o "$@"

# The toolchain of a function comes from its address (scripts/layout.py).
$(FUNCTION_BUILD)/%.gcc.s: $(FUNCTION_BUILD)/%.i \
	$(SYMBOLS) $(SDK_OBJECTS) scripts/layout.py | $(TOOLCHAIN_STAMPS)
	@mkdir -p "$(dir $@)"
	@bad="$(filter-out $(FUNCTION_CFLAGS_ALLOWED),$(call function_cflags,$*))"; \
	test -z "$$bad" || { \
		echo "$*: unsupported // CFLAGS: $$bad (allowed: $(or $(strip $(FUNCTION_CFLAGS_ALLOWED)),none))" >&2; \
		exit 1; \
	}
	@case "$(call function_toolchain,$*)" in \
	sdk) \
		echo "$(SDK_CC1) $(SDK_CC1FLAGS) $(call function_cflags,$*) $< -o $@"; \
		$(SDK_CC1) $(SDK_CC1FLAGS) $(call function_cflags,$*) "$<" -o "$@";; \
	libsn) \
		echo "$(LIBSN_CC1) $(LIBSN_CC1FLAGS) $(call function_cflags,$*) $< -o $@"; \
		$(LIBSN_CC1) $(LIBSN_CC1FLAGS) $(call function_cflags,$*) "$<" -o "$@";; \
	game) \
		echo "$(CC) $(FUNCTION_CCFLAGS) $(call function_cflags,$*) -S $< -o $@"; \
		$(CC) $(FUNCTION_CCFLAGS) $(call function_cflags,$*) -S "$<" -o "$@";; \
	*) \
		echo "$*: unknown toolchain class" >&2; exit 1;; \
	esac

$(FUNCTION_BUILD)/%.s: \
	$(FUNCTION_BUILD)/%.gcc.s \
	scripts/prepare_function_asm.py \
	scripts/data_symbols.py \
	scripts/prepare_sdk_asm.py \
	scripts/layout.py \
	$(SDK_OBJECTS) \
	| $(TOOLCHAIN_STAMPS)
	@mkdir -p "$(dir $@)"
	@toolchain="$(call function_toolchain,$*)"; \
	case "$$toolchain" in \
	sdk) \
		echo "$(PY) scripts/prepare_sdk_asm.py $< $@"; \
		$(PY) scripts/prepare_sdk_asm.py "$<" "$@";; \
	game|libsn) \
		limit="$(SMALL_DATA_LIMIT)"; \
		[ "$$toolchain" = game ] || limit="$(LIBSN_SMALL_DATA_LIMIT)"; \
		echo "$(PY) scripts/prepare_function_asm.py --small-data-limit $$limit $< -> $@"; \
		$(PY) scripts/prepare_function_asm.py \
			--gcc-asm "$<" \
			--output "$@" \
			--maspsx "$(ROOT)/tools/maspsx/maspsx.py" \
			--aspsx-version "$(ASPSX_VERSION)" \
			--small-data-limit "$$limit" \
			--expand-div;; \
	*) \
		echo "$*: unknown toolchain class" >&2; exit 1;; \
	esac

# A function file is compared alone, so the library's as flags get
# -no-pad-sections here.
$(FUNCTION_BUILD)/%.o: $(FUNCTION_BUILD)/%.s | $(TOOLCHAIN_STAMPS)
	@mkdir -p "$(dir $@)"
	@if [ "$(call function_toolchain,$*)" = sdk ]; then \
		echo "$(AS) $(SDK_ASFLAGS) -no-pad-sections $< -o $@"; \
		$(AS) $(SDK_ASFLAGS) -no-pad-sections "$<" -o "$@"; \
	else \
		echo "$(AS) $(ASFLAGS) $< -o $@"; \
		$(AS) $(ASFLAGS) "$<" -o "$@"; \
	fi

$(FUNCTION_BUILD)/%.bin: \
	$(FUNCTION_BUILD)/%.o \
	$(ORIGINAL_ELF) \
	scripts/link_function.py \
	scripts/data_symbols.py \
	scripts/layout.py \
	$(DATA_ALIASES) \
	$(ORIGINAL_LD_SCRIPT) \
	| $(TOOLCHAIN_STAMPS)
	@mkdir -p "$(dir $@)"
	$(PY) scripts/link_function.py \
		"$*" \
		"$<" \
		"$(ORIGINAL_ELF)" \
		"$(ORIGINAL_LD_SCRIPT)" \
		"$@"

match:
	@test -n "$(FUNCTION)" || { \
		echo "Usage: make match FUNCTION=func_800239D8" >&2; \
		exit 1; \
	}
	@test -f "$(FUNCTION_C)" || { \
		echo "Missing $(FUNCTION_C)" >&2; \
		echo "Create the decompiled function as a standalone C file." >&2; \
		exit 1; \
	}
	@$(MAKE) --no-print-directory "$(FUNCTION_BIN)"
	$(PY) scripts/match_function.py \
		"$(FUNCTION)" \
		"$(TARGET)" \
		"$(ORIGINAL_ELF)" \
		"$(FUNCTION_BIN)"

check-prototypes:
	$(PY) scripts/check_prototypes.py \
		$(foreach header,$(PROTOTYPE_HEADERS),--header "$(header)") \
		--source-dir "$(FUNCTION_SRC_DIR)" \
		--unit-dir src/game \
		--unit-dir src/sdk \
		--main-c "$(MAIN_C)"

# Functions (or units, by their path under src/) the maintainer accepted with
# inline assembly that emits instructions, which scripts/validate_source.py
# reports: swl and swr at one offset (MemMove, in game/cdd). A function stays
# accepted inside its unit.
VALIDATE_ACCEPTED := MemMove

validate:
	@$(PY) scripts/validate_source.py --check \
		$(patsubst %,--accept %,$(VALIDATE_ACCEPTED)) \
		$(if $(FUNCTION),"$(FUNCTION_C)",$(if $(UNIT),$(if $(wildcard src/$(UNIT).s),$(error src/$(UNIT).s is assembly: the source policy is for C),"src/$(UNIT).c"),$(FUNCTION_SRCS) $(UNIT_SRCS)))

promote:
	@test -n "$(FUNCTION)" || { \
		echo "Usage: make promote FUNCTION=func_800239D8" >&2; \
		exit 1; \
	}
	@test -f "$(FUNCTION_C)" || { \
		echo "Missing $(FUNCTION_C)" >&2; \
		exit 1; \
	}
	@set -e; \
	$(MAKE) --no-print-directory match FUNCTION="$(FUNCTION)"; \
	$(MAKE) --no-print-directory validate FUNCTION="$(FUNCTION)"; \
	backup="$(BUILD)/main.c.promote-backup"; \
	mkdir -p "$(BUILD)"; \
	cp "$(MAIN_C)" "$$backup"; \
	trap 'cp "$$backup" "$(MAIN_C)"; rm -f "$$backup"' EXIT HUP INT TERM; \
	$(PY) scripts/promote_function.py "$(MAIN_C)" "$(FUNCTION)"; \
	$(MAKE) --no-print-directory check-prototypes; \
	$(MAKE) --no-print-directory c; \
	$(MAKE) --no-print-directory build; \
	$(MAKE) --no-print-directory verify; \
	$(MAKE) --no-print-directory relink; \
	$(MAKE) --no-print-directory objdiff-report; \
	trap - EXIT HUP INT TERM; \
	rm -f "$$backup"

format:
	@command -v "$(CLANG_FORMAT)" >/dev/null || { \
		echo "Missing clang-format" >&2; \
		exit 1; \
	}
	@set -e; \
	find src include -type f \( -name '*.c' -o -name '*.h' \) -print0 | \
	while IFS= read -r -d '' file; do \
		tmp="$$(mktemp)"; \
		if [ "$$(sed -n '1p' "$$file")" != "// SPDX-License-Identifier: AGPL-3.0-or-later" ]; then \
			printf '%s\n\n' '// SPDX-License-Identifier: AGPL-3.0-or-later' > "$$tmp"; \
			cat "$$file" >> "$$tmp"; \
			mv "$$tmp" "$$file"; \
		else \
			rm -f "$$tmp"; \
		fi; \
	done
	@find src include -type f \( -name '*.c' -o -name '*.h' \) -print0 | \
		xargs -0 "$(CLANG_FORMAT)" --style=file -i
	$(PYTHON) scripts/sort_declarations.py include/functions.h include/globals.h

sort-declarations:
	$(PYTHON) scripts/sort_declarations.py include/functions.h include/globals.h

$(ORIGINAL_ELF): \
	$(HEADER_OBJ) \
	$(HEADER_SYMS) \
	$(MAIN_ASM_OBJ) \
	$(DATA_OBJS) \
	$(ORIGINAL_LD_SCRIPT) \
	$(UNDEF_FUNCS) \
	$(UNDEF_SYMS) \
	| $(TOOLCHAIN_STAMPS)
	@mkdir -p "$(dir $@)"
	$(LD) $(ORIGINAL_LDFLAGS) \
		"$(HEADER_OBJ)" \
		"$(MAIN_ASM_OBJ)" \
		$(DATA_OBJS) \
		-o "$@"

$(ORIGINAL_BIN): $(ORIGINAL_ELF)
	@mkdir -p "$(dir $@)"
	$(OBJCOPY) -O binary "$<" "$@"

original-verify: verify-input $(ORIGINAL_BIN)
	@echo "== Original all-assembly reference =="
	@stat -c '%n %s bytes' "$(TARGET)" "$(ORIGINAL_BIN)"
	@sha1sum "$(TARGET)" "$(ORIGINAL_BIN)"
	@if cmp -s "$(TARGET)" "$(ORIGINAL_BIN)"; then \
		echo "MATCH"; \
	else \
		echo "MISMATCH"; \
		echo "First differences:"; \
		cmp -l "$(TARGET)" "$(ORIGINAL_BIN)" | head -40 || true; \
		exit 1; \
	fi

$(ELF): $(ORIGINAL_ELF)
	@mkdir -p "$(dir $@)"
	cp "$(ORIGINAL_ELF)" "$@"

link: $(ELF)

$(BIN): $(ORIGINAL_BIN) $(MAIN_C) $(wildcard src/functions/*.c) $(HEADERS)
	@set -e; \
	mkdir -p "$(dir $@)"; \
	cp "$(ORIGINAL_BIN)" "$@"; \
	functions="$$(sed -n 's/^[[:space:]]*#include[[:space:]]*"functions\/\([A-Za-z_][A-Za-z0-9_]*\)\.c"[[:space:]]*$$/\1/p' "$(MAIN_C)")"; \
	for fn in $$functions; do \
		echo "== Verifying promoted $$fn =="; \
		$(MAKE) --no-print-directory match FUNCTION="$$fn"; \
		addr="$$( $(NM) -n "$(ORIGINAL_ELF)" | awk -v symbol="$$fn" '$$3 == symbol { print $$1; exit }' )"; \
		test -n "$$addr" || { \
			echo "Missing address for $$fn in original ELF" >&2; \
			exit 1; \
		}; \
		addr_num="$$((16#$$addr))"; \
		rom_offset="$$((addr_num - 0x80010000 + 0x800))"; \
		test "$$rom_offset" -ge 0 || { \
			echo "Invalid ROM offset for $$fn" >&2; \
			exit 1; \
		}; \
		bin="$(FUNCTION_BUILD)/$$fn.bin"; \
		test -f "$$bin" || { \
			echo "Missing verified function binary: $$bin" >&2; \
			exit 1; \
		}; \
		size="$$(stat -c '%s' "$$bin")"; \
		target_size="$$(stat -c '%s' "$@")"; \
		test "$$size" -gt 0 || { \
			echo "Empty function binary for $$fn" >&2; \
			exit 1; \
		}; \
		end="$$(($$rom_offset + $$size))"; \
		test "$$end" -le "$$target_size" || { \
			echo "Function $$fn extends beyond output binary" >&2; \
			exit 1; \
		}; \
		echo "Patching $$fn at ROM offset 0x$$(printf '%X' "$$rom_offset") ($$size bytes)"; \
		dd if="$$bin" of="$@" bs=1 seek="$$rom_offset" conv=notrunc status=none; \
	done

build: $(TOOLCHAIN_STAMPS) $(BIN)

verify: verify-input $(BIN)
	@echo
	@echo "== Size =="
	@stat -c '%n %s bytes' "$(TARGET)" "$(BIN)"
	@echo
	@echo "== SHA-1 =="
	@sha1sum "$(TARGET)" "$(BIN)"
	@echo
	@echo "== Binary comparison =="
	@if cmp -s "$(TARGET)" "$(BIN)"; then \
		echo "MATCH"; \
	else \
		echo "MISMATCH"; \
		echo; \
		echo "First differences:"; \
		cmp -l "$(TARGET)" "$(BIN)" | head -40 || true; \
		exit 1; \
	fi

clean:
	rm -rf "$(BUILD)"
	rm -rf "$(NONMATCH_DIR)"

distclean: clean
	rm -rf "$(VENV)"

OBJDIFF_BUILD := $(BUILD)/objdiff
OBJDIFF_TARGET_BUILD := $(OBJDIFF_BUILD)/target
OBJDIFF_TARGET_SRC_BUILD := $(OBJDIFF_BUILD)/target-src
OBJDIFF_REPORT := .decomp/report.json

FUNCTION_SRCS := $(wildcard src/functions/*.c)
FUNCTION_OBJS := $(patsubst src/functions/%.c,$(FUNCTION_BUILD)/%.o,$(FUNCTION_SRCS))

OBJDIFF_TARGET_SRCS := $(wildcard $(NONMATCH_DIR)/*.s)
OBJDIFF_TARGET_OBJS := $(patsubst $(NONMATCH_DIR)/%.s,$(OBJDIFF_TARGET_BUILD)/%.o,$(OBJDIFF_TARGET_SRCS))
OBJDIFF_UNIT_TARGET_OBJS := $(patsubst %,$(OBJDIFF_TARGET_BUILD)/units/%.o,$(RETIRED_UNITS))

objdiff-targets: split
	@$(MAKE) --no-print-directory objdiff-targets-after-split

objdiff-targets-after-split: $(OBJDIFF_TARGET_OBJS) $(OBJDIFF_UNIT_TARGET_OBJS)

$(OBJDIFF_TARGET_BUILD)/%.o: $(NONMATCH_DIR)/%.s \
	$(SPLIT_STAMP) \
	include/macro.inc \
	$(SELF_MAKEFILE) \
	| $(TOOLCHAIN_STAMPS)
	@mkdir -p "$(OBJDIFF_TARGET_SRC_BUILD)" "$(dir $@)"
	@tmp="$(OBJDIFF_TARGET_SRC_BUILD)/$*.s.tmp"; \
	out="$(OBJDIFF_TARGET_SRC_BUILD)/$*.s"; \
	{ \
		printf '%s\n' '.include "macro.inc"'; \
		printf '%s\n' '.set noat'; \
		printf '%s\n' '.set noreorder'; \
		printf '%s\n' '.section .text, "ax"'; \
		cat "$<"; \
	} > "$$tmp"; \
	mv "$$tmp" "$$out"; \
	$(AS) $(ASFLAGS) "$$out" -o "$@"

# The target of a retired unit: the assembly of its functions in ROM order,
# the functions its object defines (scripts/units.py).
$(OBJDIFF_TARGET_BUILD)/units/%.o: $(UNIT_BUILD)/%.o \
	$(SPLIT_STAMP) \
	include/macro.inc \
	scripts/units.py \
	| $(TOOLCHAIN_STAMPS)
	@mkdir -p "$(dir $(OBJDIFF_TARGET_SRC_BUILD)/units/$*)" "$(dir $@)"
	@set -e; \
	out="$(OBJDIFF_TARGET_SRC_BUILD)/units/$*.s"; \
	functions="$$($(PY) scripts/units.py functions "$<")"; \
	{ \
		printf '%s\n' '.include "macro.inc"'; \
		printf '%s\n' '.set noat'; \
		printf '%s\n' '.set noreorder'; \
		printf '%s\n' '.section .text, "ax"'; \
		for fn in $$functions; do cat "$(NONMATCH_DIR)/$$fn.s"; done; \
	} > "$$out.tmp"; \
	mv "$$out.tmp" "$$out"; \
	$(AS) $(ASFLAGS) "$$out" -o "$@"

objdiff-base: $(FUNCTION_OBJS) $(RETIRED_UNIT_OBJS)

objdiff-config: objdiff-targets objdiff-base
	$(PY) scripts/generate_objdiff_config.py --linked-units $(UNITS)

objdiff-report: objdiff-config
	@command -v objdiff-cli >/dev/null || { \
		echo "Missing objdiff-cli in PATH." >&2; \
		exit 1; \
	}
	@mkdir -p "$(dir $(OBJDIFF_REPORT))"
	objdiff-cli report generate -p . -o "$(OBJDIFF_REPORT)" -f json
	@$(PY) -c 'import json; p="$(OBJDIFF_REPORT)"; d=json.load(open(p, encoding="utf-8")); fmt=lambda m: "%.2f%% code, %d/%d functions" % (m.get("matched_code_percent", 0.0), m.get("matched_functions", 0), m.get("total_functions", 0)); print("Objdiff: " + fmt(d["measures"])); [print("  %-12s %s" % (c["id"] + ":", fmt(c["measures"]))) for c in d.get("categories", []) if c["id"] != "main"]'

# Real link: the units in the original link order, from src/ and config/ alone.
# The image must equal the original: this is the gate. With a shorter UNITS the
# rest comes from the disassembly, one object per function. `make build` still
# patches the original image and is kept as the per function check.
RELINK_BUILD := $(BUILD)/relink
RELINK_LD_SCRIPT := $(RELINK_BUILD)/slus_004.25.ld
RELINK_ELF := $(RELINK_BUILD)/slus_004.25.elf
RELINK_BIN := $(RELINK_BUILD)/SLUS_004.25
RELINK_DATA_SRC := $(RELINK_BUILD)/data/58B78.sections.s
RELINK_DATA_OBJ := $(RELINK_BUILD)/data/58B78.sections.o

RELINK_C_FUNCS := $(shell sed -n 's|^\#include "functions/\([A-Za-z0-9_]*\)\.c"$$|\1|p' $(MAIN_C))
RELINK_ASM_FUNCS := $(shell sed -n 's|^INCLUDE_ASM("asm/nonmatchings/main", \([A-Za-z0-9_]*\));$$|\1|p' $(MAIN_C))
RELINK_OBJS := \
	$(patsubst %,$(FUNCTION_BUILD)/%.o,$(RELINK_C_FUNCS)) \
	$(patsubst %,$(OBJDIFF_TARGET_BUILD)/%.o,$(RELINK_ASM_FUNCS))

# Translation units: `make relink` links each src/<unit>.c or src/<unit>.s of
# UNITS as one object. A unit's functions must be consecutive in the ROM.
# src/sdk/ builds with the Sony library toolchain, src/sdk/libsn/ with LIBSN's,
# src/game/ with the game's, where only the small data the unit defines,
# initialized or tentative, is reached through $gp. A unit starts by including
# its function files, which stay the per function check; once they are retired,
# src/main.c has an INCLUDE_UNIT line in their place, `make match-unit` checks
# the unit and objdiff counts it as one entry.
# With a shorter UNITS each unit replaces the functions and data labels it
# defines and the labels config/unit_labels.txt gives it
# (scripts/gen_link_script.py --unit). `UNITS=` links one object per function,
# and the assembly of a retired unit's functions.
UNITS ?= $(RETIRED_UNITS)
UNIT_OBJS := $(patsubst %,$(UNIT_BUILD)/%.o,$(UNITS))
UNIT_LABELS := config/unit_labels.txt
UNIT_SCRIPT_FLAGS := \
	$(patsubst %,--unit %,$(UNIT_OBJS)) \
	$(if $(strip $(UNITS)),--unit-labels "$(UNIT_LABELS)")
# A retired unit left out of UNITS links the assembly of its functions.
RELINK_RETIRED_ASM := $(if $(filter-out $(UNITS),$(RETIRED_UNITS)),$(OBJDIFF_TARGET_OBJS))
# The whole list links from the units alone (scripts/link_units.py). A shorter
# one, or an INCLUDE_ASM line in src/main.c, takes the rest from the
# disassembly (scripts/gen_link_script.py).
COMMONS := config/commons.txt
ifeq ($(sort $(UNITS) $(RELINK_ASM_FUNCS)),$(sort $(RETIRED_UNITS)))
RELINK_SCRIPT := scripts/link_units.py
RELINK_SCRIPT_ARGS = \
	--main-c "$(MAIN_C)" \
	--unit-dir "$(UNIT_BUILD)" \
	--c-dir "$(FUNCTION_BUILD)" \
	--header "$(UNIT_BUILD)/header.o" \
	--commons "$(COMMONS)" \
	--aliases "$(DATA_ALIASES)" \
	--unit-labels "$(UNIT_LABELS)"
RELINK_DEPS := \
	$(patsubst %,$(FUNCTION_BUILD)/%.o,$(RELINK_C_FUNCS)) \
	$(UNIT_BUILD)/header.o \
	$(ASM_UNIT_SRCS) \
	$(COMMONS)
else
RELINK_SCRIPT := scripts/gen_link_script.py
RELINK_SCRIPT_ARGS = \
	--main-c "$(MAIN_C)" \
	--asm "$(MAIN_ASM_SRC)" \
	--c-dir "$(FUNCTION_BUILD)" \
	--asm-dir "$(OBJDIFF_TARGET_BUILD)" \
	--unit-dir "$(UNIT_BUILD)" \
	--header "$(HEADER_OBJ)" \
	--data "$(RELINK_DATA_OBJ)" \
	--data-src $(DATA_SRCS) \
	--symbols "$(UNDEF_SYMS)" "$(UNDEF_FUNCS)" \
	--aliases "$(DATA_ALIASES)" \
	$(UNIT_SCRIPT_FLAGS)
RELINK_DEPS := \
	$(RELINK_OBJS) \
	$(HEADER_OBJ) \
	$(RELINK_DATA_OBJ) \
	$(MAIN_ASM_SRC) \
	$(UNDEF_SYMS) \
	$(UNDEF_FUNCS) \
	$(RELINK_RETIRED_ASM) \
	$(DATA_SRCS) \
	scripts/jump_tables.py
endif
# The relink script depends on the list itself, not only on the objects.
UNITS_STAMP := $(RELINK_BUILD)/units.stamp

$(UNITS_STAMP): FORCE
	@mkdir -p "$(dir $@)"
	@echo "$(strip $(UNITS))" | cmp -s - "$@" || echo "$(strip $(UNITS))" > "$@"

FORCE:

$(UNIT_BUILD)/%.i: src/%.c $(wildcard src/functions/*.c) $(HEADERS) | $(TOOLCHAIN_STAMPS)
	@mkdir -p "$(dir $@)"
	$(CPP) $(CPPFLAGS) "$<" -o "$@"

$(UNIT_BUILD)/sdk/%.gcc.s: $(UNIT_BUILD)/sdk/%.i | $(TOOLCHAIN_STAMPS)
	$(SDK_CC1) $(SDK_CC1FLAGS) "$<" -o "$@"

$(UNIT_BUILD)/sdk/%.s: $(UNIT_BUILD)/sdk/%.gcc.s scripts/prepare_sdk_asm.py scripts/layout.py
	$(PY) scripts/prepare_sdk_asm.py "$<" "$@"

$(UNIT_BUILD)/sdk/%.o: $(UNIT_BUILD)/sdk/%.s | $(TOOLCHAIN_STAMPS)
	$(AS) $(SDK_ASFLAGS) "$<" -o "$@"

$(UNIT_BUILD)/game/%.gcc.s: $(UNIT_BUILD)/game/%.i | $(TOOLCHAIN_STAMPS)
	$(CC) $(FUNCTION_CCFLAGS) -S "$<" -o "$@"

$(UNIT_BUILD)/game/%.s: \
	$(UNIT_BUILD)/game/%.gcc.s \
	scripts/prepare_function_asm.py \
	scripts/data_symbols.py \
	| $(TOOLCHAIN_STAMPS)
	$(PY) scripts/prepare_function_asm.py \
		--gcc-asm "$<" \
		--output "$@" \
		--maspsx "$(ROOT)/tools/maspsx/maspsx.py" \
		--aspsx-version "$(ASPSX_VERSION)" \
		--small-data-limit "$(SMALL_DATA_LIMIT)" \
		--expand-div

$(UNIT_BUILD)/game/%.o: $(UNIT_BUILD)/game/%.s | $(TOOLCHAIN_STAMPS)
	$(AS) $(ASFLAGS) "$<" -o "$@"

# The units handwritten in assembly, src/<unit>.s, and the PS-X EXE header.
# The Sony library's flags pad each section to 16 bytes, as its original
# assembler did; LIBSN's and the game's do not.
ASM_UNIT_OBJS := $(patsubst src/%.s,$(UNIT_BUILD)/%.o,$(ASM_UNIT_SRCS))

$(ASM_UNIT_OBJS): $(UNIT_BUILD)/%.o: src/%.s include/macro.inc include/gte_macros.inc | $(TOOLCHAIN_STAMPS)
	@mkdir -p "$(dir $@)"
	$(AS) $(if $(filter-out sdk/libsn/%,$(filter sdk/%,$*)),$(SDK_ASFLAGS),$(ASFLAGS)) "$<" -o "$@"

# LIBSN objects build like a game unit with no small data (make picks these
# rules over the src/sdk/ ones: their stem is shorter).
$(UNIT_BUILD)/sdk/libsn/%.gcc.s: $(UNIT_BUILD)/sdk/libsn/%.i | $(TOOLCHAIN_STAMPS)
	$(LIBSN_CC1) $(LIBSN_CC1FLAGS) "$<" -o "$@"

$(UNIT_BUILD)/sdk/libsn/%.s: \
	$(UNIT_BUILD)/sdk/libsn/%.gcc.s \
	scripts/prepare_function_asm.py \
	scripts/data_symbols.py \
	| $(TOOLCHAIN_STAMPS)
	$(PY) scripts/prepare_function_asm.py \
		--gcc-asm "$<" \
		--output "$@" \
		--maspsx "$(ROOT)/tools/maspsx/maspsx.py" \
		--aspsx-version "$(ASPSX_VERSION)" \
		--small-data-limit "$(LIBSN_SMALL_DATA_LIMIT)" \
		--expand-div

$(UNIT_BUILD)/sdk/libsn/%.o: $(UNIT_BUILD)/sdk/libsn/%.s | $(TOOLCHAIN_STAMPS)
	$(AS) $(ASFLAGS) "$<" -o "$@"

# make match-unit UNIT=game/pad: link the unit in its ROM range and compare
# its code, jump tables and data (scripts/match_unit.py). Without UNIT, every
# unit of UNITS and every retired one.
UNIT ?=

match-unit: verify-input $(ORIGINAL_ELF) $(ORIGINAL_LD_SCRIPT)
	@set -e; \
	for unit in $(or $(UNIT),$(sort $(UNITS) $(RETIRED_UNITS))); do \
		test -f "src/$$unit.c" || test -f "src/$$unit.s" || { echo "Missing src/$$unit.c" >&2; exit 1; }; \
		$(MAKE) --no-print-directory "$(UNIT_BUILD)/$$unit.o"; \
		$(PY) scripts/match_unit.py "$$unit" "$(UNIT_BUILD)/$$unit.o" \
			--original-exe "$(TARGET)" \
			--original-elf "$(ORIGINAL_ELF)" \
			--ld-script "$(ORIGINAL_LD_SCRIPT)" \
			--unit-labels "$(UNIT_LABELS)"; \
	done

$(RELINK_DATA_SRC): \
	$(DATA_SRCS) \
	$(MAIN_ASM_SRC) \
	$(ORIGINAL_LD_SCRIPT) \
	$(DATA_ALIASES) \
	scripts/split_data.py
	@mkdir -p "$(dir $@)"
	$(PY) scripts/split_data.py $(DATA_SRCS) \
		--asm "$(MAIN_ASM_SRC)" \
		--splat-ld "$(ORIGINAL_LD_SCRIPT)" \
		--aliases "$(DATA_ALIASES)" \
		-o "$@"

$(RELINK_DATA_OBJ): $(RELINK_DATA_SRC) | $(TOOLCHAIN_STAMPS)
	$(AS) $(ASFLAGS) "$<" -o "$@"

$(RELINK_LD_SCRIPT): \
	$(RELINK_DEPS) \
	$(MAIN_C) \
	$(DATA_ALIASES) \
	$(UNIT_OBJS) \
	$(RETIRED_UNIT_OBJS) \
	$(UNITS_STAMP) \
	$(UNIT_LABELS) \
	scripts/link_units.py \
	scripts/gen_link_script.py \
	scripts/layout.py \
	scripts/units.py \
	| $(TOOLCHAIN_STAMPS)
	$(PY) $(RELINK_SCRIPT) $(RELINK_SCRIPT_ARGS) -o "$@"

$(RELINK_ELF): $(RELINK_LD_SCRIPT) | $(TOOLCHAIN_STAMPS)
	$(LD) -EL -nostdlib --no-check-sections --emit-relocs \
		-T "$(RELINK_LD_SCRIPT)" \
		-Map "$(RELINK_BUILD)/slus_004.25.map" \
		-o "$@"

# The PS-X EXE image is padded to a 2048 byte boundary; the padding is the
# start of .sbss.
$(RELINK_BIN): $(RELINK_ELF) | $(TOOLCHAIN_STAMPS)
	$(OBJCOPY) -O binary "$<" "$@"
	truncate -s %2048 "$@"

relink: verify-input $(RELINK_BIN)
	@echo "== Relinked image =="
	@stat -c '%n %s bytes' "$(TARGET)" "$(RELINK_BIN)"
	@sha1sum "$(TARGET)" "$(RELINK_BIN)"
	@if cmp -s "$(TARGET)" "$(RELINK_BIN)"; then \
		echo "MATCH"; \
	else \
		echo "MISMATCH"; \
		echo "First differences:"; \
		cmp -l "$(TARGET)" "$(RELINK_BIN)" | head -40 || true; \
		exit 1; \
	fi

# Shift test (scripts/shift_test.py): relink with SHIFT_BYTES zero bytes
# before SHIFT_AT and check that every symbol, reference, %gp_rel access and
# the header's entry point moved. SHIFT_AT is a symbol at the start of a
# unit's section, the first config/unit_labels.txt label of a unit or a common;
# with a shorter UNITS, a function or a data label. The library's sections are
# aligned to 16 bytes, so SHIFT_BYTES must be a multiple of 16.
SHIFT_AT ?= firstfile
SHIFT_BYTES ?= 16

shift-test: relink
	$(PY) scripts/shift_test.py --label "$(SHIFT_AT)" --bytes "$(SHIFT_BYTES)" \
		--build "$(RELINK_BUILD)/shift" --base-elf "$(RELINK_ELF)" \
		--script "$(RELINK_SCRIPT)" --script-args $(RELINK_SCRIPT_ARGS)
