SHELL := /usr/bin/env bash

PYTHON ?= python3
VENV ?= .venv
PY := $(VENV)/bin/python
PIP := $(PY) -m pip

ROOT := $(CURDIR)

TARGET := iso/us/SLUS_004.25

CONFIG_DIR := config/slus_004.25
CONFIG := $(CONFIG_DIR)/splat.yaml

SYMBOLS := symbols/slus_004.25.txt

# The link: the units in the original order, the commons, the second names and
# the labels of the units' anonymous data.
LINK_ORDER := config/link_order.txt
COMMONS := config/commons.txt
DATA_ALIASES := config/data_aliases.txt
UNIT_LABELS := config/unit_labels.txt

BUILD := build
ASM_BUILD := $(BUILD)/asm
UNIT_BUILD := $(BUILD)/units

ELF := $(BUILD)/slus_004.25.elf
BIN := $(BUILD)/SLUS_004.25
LD_SCRIPT := $(BUILD)/slus_004.25.ld

# The disassembly linked alone: the checks take the original addresses from it.
ORIGINAL_ELF := $(BUILD)/slus_004.25.original.elf
ORIGINAL_BIN := $(BUILD)/SLUS_004.25.original
ORIGINAL_LD_SCRIPT := $(BUILD)/slus_004.25.original.ld

# Splat's output (splat.yaml).
UNDEF_FUNCS := asm/undefined_funcs_auto.txt
UNDEF_SYMS := asm/undefined_syms_auto.txt
HEADER_SRC := asm/header.s
MAIN_ASM_SRC := asm/800.s
DATA_SRC := asm/data/58B78.data.s
NONMATCH_DIR := asm/nonmatchings/main

HEADER_OBJ := $(ASM_BUILD)/header.o
MAIN_ASM_OBJ := $(ASM_BUILD)/800.o
DATA_OBJ := $(ASM_BUILD)/data/58B78.data.o

# Every C object depends on every header. Per-file dependencies would save
# little: nearly every unit includes decomp.h. The directories change when a
# header is added or removed.
HEADERS := include include/psyq $(wildcard include/*.h include/psyq/*.h)

# The flags are in this file.
MASPSX_SRCS := $(wildcard tools/maspsx/*.py tools/maspsx/maspsx/*.py)

UNIT_SRCS := $(wildcard src/game/*.c src/sdk/*/*.c)
ASM_UNIT_SRCS := src/header.s $(wildcard src/game/*.s src/sdk/*/*.s)
UNITS := $(shell sed -n 's|^[[:space:]]*\([A-Za-z0-9_/]\{1,\}\).*|\1|p' $(LINK_ORDER))

# Without its source, an old object of a listed unit would still link.
UNITS_WITHOUT_SOURCE := $(filter-out $(patsubst src/%,%,$(basename $(UNIT_SRCS) $(ASM_UNIT_SRCS))),$(UNITS))
ifneq ($(UNITS_WITHOUT_SOURCE),)
$(error $(LINK_ORDER) lists units without a source under src/: $(UNITS_WITHOUT_SOURCE))
endif

UNIT_OBJS := $(patsubst %,$(UNIT_BUILD)/%.o,$(UNITS))
HEADER_UNIT_OBJ := $(UNIT_BUILD)/header.o

PROTOTYPE_HEADERS := include/functions.h include/frame.h include/lines.h include/main.h include/tiles.h include/level.h include/physics.h include/path.h include/world.h include/cd.h include/music.h include/heap.h include/rng.h include/cdd.h include/vram.h include/camera.h include/anim.h include/collision_box.h include/text.h include/sprite_table.h include/sprite.h include/particle.h include/solid.h include/actor.h include/collision.h include/entity_event.h include/script_native.h include/script.h include/ride.h include/entity_script.h include/trigger.h include/beam_trail.h include/entity_point.h include/sound.h include/particle_fx.h include/hud.h include/results.h include/script_globals.h include/prof.h include/card.h include/movie.h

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

# The Sony library (src/sdk/) was built with a Cygnus GCC 2.7.2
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

# LIBSN (SN Systems' library, src/sdk/libsn/) was built like a game: the
# stock GCC 2.7.2 cc1 with no small data, then ASPSX (maspsx) and the game's
# assembler flags. Only its cc1 is called, on preprocessed input.
LIBSN_CC1FLAGS := \
	-quiet \
	-O2 \
	-G0 \
	-fno-builtin

LIBSN_SMALL_DATA_LIMIT := 0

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
	verify-input \
	split \
	prepare \
	build \
	verify \
	shift-test \
	original-verify \
	match-unit \
	check-prototypes \
	validate \
	format \
	sort-declarations \
	objdiff-config \
	objdiff-report \
	clean \
	distclean

.DELETE_ON_ERROR:

.DEFAULT_GOAL := all

all: build

help:
	@printf '%s\n' \
		'make venv              Create the local Python virtual environment' \
		'make install           Install pinned Python dependencies' \
		'make tools             Initialize the Git submodules' \
		'make toolchain         Install GCC 2.8.1 PSX, GCC pre970318, GCC 2.7.2 PSX and binutils 2.42 in-tree' \
		'make check-toolchain   Report whether the in-tree toolchain is present' \
		'make versions          Print Python/splat/spimdisasm versions' \
		'make info              Inspect SLUS_004.25 and print PS-X EXE header fields' \
		'make verify-input      Verify that the local SLUS_004.25 exists' \
		'make split             Run Splat and write one assembly file per function' \
		'make build             Link build/SLUS_004.25 from the translation units (no ROM needed)' \
		'make verify            Build and compare build/SLUS_004.25 with the original' \
		'make shift-test        Link with padding (SHIFT_AT, SHIFT_BYTES) and check that everything moved' \
		'make match-unit UNIT=game/pad  Link one translation unit in its ROM range and compare it (no UNIT: all)' \
		'make original-verify   Link the disassembly alone and compare it' \
		'make format            Format C/H files and add the AGPL SPDX header' \
		'make sort-declarations Sort declarations in functions.h and globals.h' \
		'make check-prototypes  Verify header prototypes against C definitions' \
		'make validate          Check the C units against the source policy (UNIT= for one)' \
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
	$(PYTHON) scripts/inspect_psx_exe.py "$(TARGET)"

# splat's linker script aligns the end of 800.o's .text to 16 bytes; the ROM's
# data follows the code at 0x80068378, so the recipe removes that ALIGN.
# A change of the symbols file (a rename) splits again.
$(SPLAT_STAMP): $(CONFIG) $(SYMBOLS) | verify-input
	@test -x "$(PY)" || { \
		echo "Missing Python environment: $(PY)" >&2; \
		echo "Run 'make install' first." >&2; \
		exit 1; \
	}
	@mkdir -p "$(BUILD)"
	$(PY) -m splat split "$(CONFIG)"
	@perl -0pi -e \
		's{(build/asm/800\.o\(\.text\);\n)[[:space:]]*\. = ALIGN\(\., 16\);\n}{$$1}' \
		linker/slus_004.25.ld
	cp "linker/slus_004.25.ld" "$(ORIGINAL_LD_SCRIPT)"
	@touch "$@"

$(ORIGINAL_LD_SCRIPT): $(SPLAT_STAMP)

# Side effects of $(SPLAT_STAMP); the recipe only fails loudly when someone
# deletes a file but keeps the stamp.
$(HEADER_SRC) $(MAIN_ASM_SRC) $(DATA_SRC) $(UNDEF_SYMS) $(UNDEF_FUNCS): $(SPLAT_STAMP)
	@test -f "$@" || { \
		echo "Missing $@; run 'make clean' and try again." >&2; \
		exit 1; \
	}

$(SPLIT_STAMP): $(MAIN_ASM_SRC) $(DATA_SRC) $(UNDEF_SYMS) scripts/split_800_functions.py scripts/layout.py
	@mkdir -p "$(BUILD)"
	@rm -rf "$(NONMATCH_DIR)"
	$(PYTHON) scripts/split_800_functions.py "$(MAIN_ASM_SRC)" "$(NONMATCH_DIR)" \
		--data "$(DATA_SRC)" --symbols "$(UNDEF_SYMS)"
	@touch "$@"

prepare: $(SPLAT_STAMP) $(SPLIT_STAMP)

split: verify-input install $(CONFIG)
	@$(MAKE) --no-print-directory prepare

$(HEADER_OBJ) $(MAIN_ASM_OBJ) $(DATA_OBJ): $(ASM_BUILD)/%.o: asm/%.s include/macro.inc include/gte_macros.inc | $(TOOLCHAIN_STAMPS)
	@mkdir -p "$(dir $@)"
	$(AS) $(ASFLAGS) "$<" -o "$@"

$(ORIGINAL_ELF): \
	$(HEADER_OBJ) \
	$(MAIN_ASM_OBJ) \
	$(DATA_OBJ) \
	$(ORIGINAL_LD_SCRIPT) \
	$(UNDEF_FUNCS) \
	$(UNDEF_SYMS) \
	| $(TOOLCHAIN_STAMPS)
	$(LD) $(ORIGINAL_LDFLAGS) "$(HEADER_OBJ)" "$(MAIN_ASM_OBJ)" "$(DATA_OBJ)" -o "$@"

$(ORIGINAL_BIN): $(ORIGINAL_ELF)
	$(OBJCOPY) -O binary "$<" "$@"

# $(call compare_image,image): compare an image with the original.
define compare_image
	@stat -c '%n %s bytes' "$(TARGET)" "$(1)"
	@sha1sum "$(TARGET)" "$(1)"
	@if cmp -s "$(TARGET)" "$(1)"; then \
		echo "MATCH"; \
	else \
		echo "MISMATCH"; \
		echo "First differences:"; \
		cmp -l "$(TARGET)" "$(1)" | head -40 || true; \
		exit 1; \
	fi
endef

original-verify: verify-input $(ORIGINAL_BIN)
	$(call compare_image,$(ORIGINAL_BIN))

# The executable: every unit in the original link order, from src/ and config/
# alone. The directory of a unit chooses its toolchain.
$(UNIT_BUILD)/%.i: src/%.c $(HEADERS) Makefile | $(TOOLCHAIN_STAMPS)
	@mkdir -p "$(dir $@)"
	$(CPP) $(CPPFLAGS) "$<" -o "$@"

# src/game/: only the small data the unit defines, initialized or tentative, is
# reached through $gp.
$(UNIT_BUILD)/game/%.gcc.s: $(UNIT_BUILD)/game/%.i | $(TOOLCHAIN_STAMPS)
	$(CC) $(CCFLAGS) -S "$<" -o "$@"

$(UNIT_BUILD)/game/%.s: \
	$(UNIT_BUILD)/game/%.gcc.s \
	scripts/prepare_function_asm.py \
	scripts/data_symbols.py \
	$(MASPSX_SRCS) \
	| $(TOOLCHAIN_STAMPS)
	$(PYTHON) scripts/prepare_function_asm.py \
		--gcc-asm "$<" \
		--output "$@" \
		--maspsx "$(ROOT)/tools/maspsx/maspsx.py" \
		--aspsx-version "$(ASPSX_VERSION)" \
		--small-data-limit "$(SMALL_DATA_LIMIT)" \
		--expand-div

$(UNIT_BUILD)/game/%.o: $(UNIT_BUILD)/game/%.s | $(TOOLCHAIN_STAMPS)
	$(AS) $(ASFLAGS) "$<" -o "$@"

$(UNIT_BUILD)/sdk/%.gcc.s: $(UNIT_BUILD)/sdk/%.i | $(TOOLCHAIN_STAMPS)
	$(SDK_CC1) $(SDK_CC1FLAGS) "$<" -o "$@"

$(UNIT_BUILD)/sdk/%.s: $(UNIT_BUILD)/sdk/%.gcc.s scripts/prepare_sdk_asm.py
	$(PYTHON) scripts/prepare_sdk_asm.py "$<" "$@"

$(UNIT_BUILD)/sdk/%.o: $(UNIT_BUILD)/sdk/%.s | $(TOOLCHAIN_STAMPS)
	$(AS) $(SDK_ASFLAGS) "$<" -o "$@"

# LIBSN objects build like a game unit with no small data (make picks these
# rules over the src/sdk/ ones: their stem is shorter).
$(UNIT_BUILD)/sdk/libsn/%.gcc.s: $(UNIT_BUILD)/sdk/libsn/%.i | $(TOOLCHAIN_STAMPS)
	$(LIBSN_CC1) $(LIBSN_CC1FLAGS) "$<" -o "$@"

$(UNIT_BUILD)/sdk/libsn/%.s: \
	$(UNIT_BUILD)/sdk/libsn/%.gcc.s \
	scripts/prepare_function_asm.py \
	scripts/data_symbols.py \
	$(MASPSX_SRCS) \
	| $(TOOLCHAIN_STAMPS)
	$(PYTHON) scripts/prepare_function_asm.py \
		--gcc-asm "$<" \
		--output "$@" \
		--maspsx "$(ROOT)/tools/maspsx/maspsx.py" \
		--aspsx-version "$(ASPSX_VERSION)" \
		--small-data-limit "$(LIBSN_SMALL_DATA_LIMIT)" \
		--expand-div

$(UNIT_BUILD)/sdk/libsn/%.o: $(UNIT_BUILD)/sdk/libsn/%.s | $(TOOLCHAIN_STAMPS)
	$(AS) $(ASFLAGS) "$<" -o "$@"

# The units handwritten in assembly, src/<unit>.s, and the PS-X EXE header.
# The Sony library's flags pad each section to 16 bytes, as its original
# assembler did; LIBSN's and the game's do not.
ASM_UNIT_OBJS := $(patsubst src/%.s,$(UNIT_BUILD)/%.o,$(ASM_UNIT_SRCS))

$(ASM_UNIT_OBJS): $(UNIT_BUILD)/%.o: src/%.s include/macro.inc include/gte_macros.inc Makefile | $(TOOLCHAIN_STAMPS)
	@mkdir -p "$(dir $@)"
	$(AS) $(if $(filter-out sdk/libsn/%,$(filter sdk/%,$*)),$(SDK_ASFLAGS),$(ASFLAGS)) "$<" -o "$@"

# The sources are prerequisites so that a unit missing from $(LINK_ORDER) stops
# the link.
$(LD_SCRIPT): \
	$(UNIT_OBJS) \
	$(UNIT_SRCS) \
	$(ASM_UNIT_SRCS) \
	$(HEADER_UNIT_OBJ) \
	$(LINK_ORDER) \
	$(COMMONS) \
	$(DATA_ALIASES) \
	$(UNIT_LABELS) \
	Makefile \
	scripts/link_units.py \
	scripts/layout.py \
	scripts/units.py
	$(PYTHON) scripts/link_units.py $(LINK_ARGS) -o "$@"

LINK_ARGS := \
	--link-order "$(LINK_ORDER)" \
	--src-dir src \
	--unit-dir "$(UNIT_BUILD)" \
	--header "$(HEADER_UNIT_OBJ)" \
	--commons "$(COMMONS)" \
	--unit-labels "$(UNIT_LABELS)"

$(ELF): $(LD_SCRIPT)
	$(LD) -EL -nostdlib --no-check-sections --emit-relocs \
		-T "$(LD_SCRIPT)" \
		-Map "$(BUILD)/slus_004.25.map" \
		-o "$@"

# The PS-X EXE image is padded to a 2048 byte boundary; the padding is the
# start of .sbss.
$(BIN): $(ELF)
	$(OBJCOPY) -O binary "$<" "$@.tmp"
	truncate -s %2048 "$@.tmp"
	mv "$@.tmp" "$@"

build: $(BIN)

verify: verify-input $(BIN)
	$(call compare_image,$(BIN))

# Link again with SHIFT_BYTES zero bytes before SHIFT_AT and check that every
# symbol, reference, %gp_rel access and the header moved (scripts/shift_test.py).
# SHIFT_AT is a symbol at the start of a unit's section, the first
# config/unit_labels.txt label of a unit or a common. The library's sections are
# aligned to 16 bytes, so SHIFT_BYTES must be a multiple of 16.
SHIFT_AT ?= firstfile
SHIFT_BYTES ?= 16

shift-test: $(ELF)
	$(PYTHON) scripts/shift_test.py --label "$(SHIFT_AT)" --bytes "$(SHIFT_BYTES)" \
		--build "$(BUILD)/shift" --base-elf "$(ELF)" --script-args $(LINK_ARGS)

# Link each unit alone in its ROM range and compare it (scripts/match_unit.py):
# UNIT=game/pad for one.
UNIT ?=
CHECKED_UNITS := $(or $(UNIT),$(UNITS))

match-unit: verify-input $(ORIGINAL_ELF) $(patsubst %,$(UNIT_BUILD)/%.o,$(CHECKED_UNITS))
	@status=0; \
	for unit in $(CHECKED_UNITS); do \
		$(PYTHON) scripts/match_unit.py "$$unit" "$(UNIT_BUILD)/$$unit.o" \
			--original-exe "$(TARGET)" \
			--original-elf "$(ORIGINAL_ELF)" \
			--unit-labels "$(UNIT_LABELS)" || status=1; \
	done; \
	exit "$$status"

check-prototypes:
	$(PYTHON) scripts/check_prototypes.py \
		$(foreach header,$(PROTOTYPE_HEADERS),--header "$(header)") \
		--unit-dir src/game \
		--unit-dir src/sdk

# Functions (or units, by their path under src/) the maintainer accepted with
# inline assembly that emits instructions, which scripts/validate_source.py
# reports: swl and swr at one offset (MemMove, in game/cdd).
VALIDATE_ACCEPTED := MemMove

validate:
	@$(PYTHON) scripts/validate_source.py \
		$(patsubst %,--accept %,$(VALIDATE_ACCEPTED)) \
		$(if $(UNIT),$(if $(wildcard src/$(UNIT).c),"src/$(UNIT).c",$(error src/$(UNIT).c does not exist: the source policy is for C units)),$(UNIT_SRCS))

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

clean:
	rm -rf "$(BUILD)" asm linker

distclean: clean
	rm -rf "$(VENV)"

OBJDIFF_BUILD := $(BUILD)/objdiff
OBJDIFF_TARGET_BUILD := $(OBJDIFF_BUILD)/target
OBJDIFF_TARGET_SRC_BUILD := $(OBJDIFF_BUILD)/target-src
OBJDIFF_REPORT := .decomp/report.json

OBJDIFF_TARGET_OBJS := $(patsubst %,$(OBJDIFF_TARGET_BUILD)/%.o,$(UNITS))

# The target of a unit: the assembly of the functions its object defines, in
# ROM order (scripts/units.py).
$(OBJDIFF_TARGET_BUILD)/%.o: $(UNIT_BUILD)/%.o \
	$(SPLIT_STAMP) \
	include/macro.inc \
	scripts/units.py \
	| $(TOOLCHAIN_STAMPS)
	@mkdir -p "$(dir $(OBJDIFF_TARGET_SRC_BUILD)/$*)" "$(dir $@)"
	@set -e; \
	out="$(OBJDIFF_TARGET_SRC_BUILD)/$*.s"; \
	functions="$$($(PYTHON) scripts/units.py functions "$<")"; \
	{ \
		printf '%s\n' '.include "macro.inc"'; \
		printf '%s\n' '.set noat'; \
		printf '%s\n' '.set noreorder'; \
		printf '%s\n' '.section .text, "ax"'; \
		for fn in $$functions; do cat "$(NONMATCH_DIR)/$$fn.s"; done; \
	} > "$$out.tmp"; \
	mv "$$out.tmp" "$$out"; \
	$(AS) $(ASFLAGS) "$$out" -o "$@"

objdiff-config: $(OBJDIFF_TARGET_OBJS) $(UNIT_OBJS)
	$(PYTHON) scripts/generate_objdiff_config.py

objdiff-report: objdiff-config
	@command -v objdiff-cli >/dev/null || { \
		echo "Missing objdiff-cli in PATH." >&2; \
		exit 1; \
	}
	@mkdir -p "$(dir $(OBJDIFF_REPORT))"
	objdiff-cli report generate -p . -o "$(OBJDIFF_REPORT)" -f json
	@$(PYTHON) -c 'import json; p="$(OBJDIFF_REPORT)"; d=json.load(open(p, encoding="utf-8")); fmt=lambda m: "%.2f%% code, %d/%d functions" % (m.get("matched_code_percent", 0.0), m.get("matched_functions", 0), m.get("total_functions", 0)); print("Objdiff: " + fmt(d["measures"])); [print("  %-12s %s" % (c["id"] + ":", fmt(c["measures"]))) for c in d.get("categories", []) if c["id"] != "main"]'
