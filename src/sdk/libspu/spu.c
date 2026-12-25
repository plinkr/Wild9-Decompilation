// SPDX-License-Identifier: AGPL-3.0-or-later
// LIBSPU SPU.OBJ.
// The functions but _spu_FsetDelayW and _spu_FsetDelayR: Ported from
// eternal-silver-sssc-decomp decomp/SLUS_006.28/src/libspu_spu_1.c,
// libspu_spu_2.c and libspu_spu_3.c (MIT, (c) 2026 Bash Alarmist). The data and
// the names of the static functions: Ported from psy-q-decomp src/spu/spu.c,
// spu_i.c and spu_sb.c (MIT, (c) 2024 the psy-q-decomp contributors). Both
// derive from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "psyq/stdarg.h" // IWYU pragma: keep

// _spu_t's first argument.
#define SPU_T_READ 0
#define SPU_T_WRITE 1
#define SPU_T_SET_ADDR 2
#define SPU_T_START 3

#define SPU_DMA_WRITE 0
#define SPU_DMA_READ 1

static void _spu_FwriteByIO(void* addr, u32 size);
static void _spu_FsetDelayW(void);
static void _spu_FsetDelayR(void);

SpuUnion* _spu_RXX = (SpuUnion*)0x1F801C00;
static volatile s32* s_SpuMadr = (volatile s32*)0x1F8010C0;
static volatile s32* s_SpuBcr = (volatile s32*)0x1F8010C4;
static volatile s32* s_SpuChcr = (volatile s32*)0x1F8010C8;
static volatile s32* s_SpuDmaControl = (volatile s32*)0x1F8010F0;
static volatile s32* s_SpuDelay = (volatile s32*)0x1F801014;
u16 _spu_tsa = 0;
s32 _spu_transMode = 0;
s32 _spu_addrMode = 0;
s32 _spu_mem_mode = 2;
s32 _spu_mem_mode_plus = 3;
s32 _spu_mem_mode_unit = 8;
s32 _spu_mem_mode_unitM = 7;
s32 _spu_inTransfer = 1;
volatile SpuTransferCallbackProc _spu_transferCallback = NULL;
volatile SpuIRQCallbackProc _spu_IRQCallback = NULL;
static u8 s_SpuDummy[16] = {7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7};
static s32 s_SpuDmaMode = 0;
static s32 s_SpuTransferAddr = 0;
static s32 s_SpuTransferBlocks = 0;

// Not static: the PsyQ signatures list it as an external symbol. The queued
// key_on, key_off, chan_fm, noise_mode and rev_mode, two halfwords each.
volatile u16 _spu_RQ[10];

s32 _spu_init(s32 bHot) {
    s32 i;
    u32 n;

    *s_SpuDmaControl |= 0xB0000;
    _spu_RXX->rxx.main_vol.left = 0;
    _spu_RXX->rxx.main_vol.right = 0;
    _spu_RXX->rxx.spucnt = 0;
    _spu_transMode = 0;
    _spu_addrMode = 0;
    _spu_tsa = 0;
    _spu_Fw1ts();
    _spu_RXX->rxx.main_vol.left = 0;
    _spu_RXX->rxx.main_vol.right = 0;
    n = 0;
    while (_spu_RXX->rxx.spustat & 0x7FF) {
        if (++n > 0xF00) {
            printf("SPU:T/O [%s]\n", "wait (reset)");
            break;
        }
    }
    _spu_mem_mode = 2;
    _spu_mem_mode_plus = 3;
    _spu_mem_mode_unit = 8;
    _spu_mem_mode_unitM = 7;
    _spu_RXX->rxx.data_trans = 4;
    _spu_RXX->rxx.rev_vol.left = 0;
    _spu_RXX->rxx.rev_vol.right = 0;
    _spu_RXX->rxx.key_off[0] = 0xFFFF;
    _spu_RXX->rxx.key_off[1] = 0xFFFF;
    _spu_RXX->rxx.rev_mode[0] = 0;
    _spu_RXX->rxx.rev_mode[1] = 0;
    for (i = 0; i < 10; i++) {
        _spu_RQ[i] = 0;
    }
    if (!bHot) {
        _spu_RXX->rxx.chan_fm[0] = 0;
        _spu_RXX->rxx.chan_fm[1] = 0;
        _spu_RXX->rxx.noise_mode[0] = 0;
        _spu_RXX->rxx.noise_mode[1] = 0;
        _spu_RXX->rxx.cd_vol.left = 0;
        _spu_RXX->rxx.cd_vol.right = 0;
        _spu_RXX->rxx.ex_vol.left = 0;
        _spu_RXX->rxx.ex_vol.right = 0;
        _spu_tsa = 0x200;
        _spu_FwriteByIO(s_SpuDummy, sizeof(s_SpuDummy));
        for (i = 0; i < 24; i++) {
            _spu_RXX->rxx.voice[i].volL = 0;
            _spu_RXX->rxx.voice[i].volR = 0;
            _spu_RXX->rxx.voice[i].pitch = 0x3FFF;
            _spu_RXX->rxx.voice[i].addr = 0x200;
            _spu_RXX->rxx.voice[i].adsr1 = 0;
            _spu_RXX->rxx.voice[i].adsr2 = 0;
        }
        _spu_RXX->rxx.key_on[0] = 0xFFFF;
        _spu_RXX->rxx.key_on[1] = 0xFF;
        _spu_Fw1ts();
        _spu_Fw1ts();
        _spu_Fw1ts();
        _spu_Fw1ts();
        _spu_RXX->rxx.key_off[0] = 0xFFFF;
        _spu_RXX->rxx.key_off[1] = 0xFF;
        _spu_Fw1ts();
        _spu_Fw1ts();
        _spu_Fw1ts();
        _spu_Fw1ts();
    }
    _spu_inTransfer = 1;
    _spu_RXX->rxx.spucnt = 0xC000;
    _spu_transferCallback = NULL;
    _spu_IRQCallback = NULL;
    return 0;
}

static void _spu_FwriteByIO(void* addr, u32 size) {
    u16 spustat;
    s32 count;
    u16* pos = addr;
    s32 i;
    u32 n;
    u16 cnt;

    spustat = _spu_RXX->rxx.spustat & 0x7FF;
    _spu_RXX->rxx.trans_addr = _spu_tsa;
    _spu_Fw1ts();
    while (size != 0) {
        count = (size > 64) ? 64 : size;
        for (i = 0; i < count; i += 2) {
            _spu_RXX->rxx.trans_fifo = *pos++;
        }
        cnt = _spu_RXX->rxx.spucnt;
        cnt &= ~0x30;
        cnt |= 0x10;
        _spu_RXX->rxx.spucnt = cnt;
        _spu_Fw1ts();
        n = 0;
        while (_spu_RXX->rxx.spustat & 0x400) {
            if (++n > 0xF00) {
                printf("SPU:T/O [%s]\n", "wait (wrdy H -> L)");
                break;
            }
        }
        _spu_Fw1ts();
        _spu_Fw1ts();
        size -= count;
    }
    cnt = _spu_RXX->rxx.spucnt;
    cnt &= ~0x30;
    _spu_RXX->rxx.spucnt = cnt;
    n = 0;
    while ((_spu_RXX->rxx.spustat & 0x7FF) != spustat) {
        if (++n > 0xF00) {
            printf("SPU:T/O [%s]\n", "wait (dmaf clear/W)");
            break;
        }
    }
}

void _spu_FiDMA(void) {
    u32 i;

    if (s_SpuDmaMode == SPU_DMA_WRITE) {
        _spu_Fw1ts();
    }
    _spu_RXX->rxx.spucnt &= ~0x30;
    i = 0;
    while (_spu_RXX->rxx.spucnt & 0x30) {
        if (++i > 0xF00) {
            break;
        }
    }
    if (_spu_transferCallback) {
        _spu_transferCallback();
    } else {
        DeliverEvent(HwSPU, EvSpCOMP);
    }
}

void _spu_Fr_(s32 addr, u16 tsa, s32 blocks) {
    _spu_RXX->rxx.trans_addr = tsa;
    _spu_Fw1ts();
    _spu_RXX->rxx.spucnt |= 0x30;
    _spu_Fw1ts();
    _spu_FsetDelayR();
    *s_SpuMadr = addr;
    *s_SpuBcr = (blocks << 16) | 0x10;
    s_SpuDmaMode = SPU_DMA_READ;
    *s_SpuChcr = 0x01000200;
}

s32 _spu_t(s32 mode, ...) {
    u32 chcr;
    u32 i;
    char* args;
    u32 arg;
    u16 want;
    u16 cnt;

    va_start(args, mode);
    switch (mode) {
    case SPU_T_SET_ADDR:
        arg = va_arg(args, u32);
        _spu_tsa = arg >> _spu_mem_mode_plus;
        _spu_RXX->rxx.trans_addr = _spu_tsa;
        break;
    case SPU_T_WRITE:
        s_SpuDmaMode = SPU_DMA_WRITE;
        i = 0;
        while (_spu_RXX->rxx.trans_addr != _spu_tsa) {
            if (++i > 0xF00) {
                return -2;
            }
        }
        cnt = _spu_RXX->rxx.spucnt;
        cnt &= ~0x30;
        cnt |= 0x20;
        _spu_RXX->rxx.spucnt = cnt;
        break;
    case SPU_T_READ:
        s_SpuDmaMode = SPU_DMA_READ;
        i = 0;
        while (_spu_RXX->rxx.trans_addr != _spu_tsa) {
            if (++i > 0xF00) {
                return -2;
            }
        }
        cnt = _spu_RXX->rxx.spucnt;
        cnt &= ~0x30;
        cnt |= 0x30;
        _spu_RXX->rxx.spucnt = cnt;
        break;
    case SPU_T_START:
        if (s_SpuDmaMode == SPU_DMA_READ) {
            want = 0x30;
        } else {
            want = 0x20;
        }
        i = 0;
        while ((_spu_RXX->rxx.spucnt & 0x30) != want) {
            if (++i > 0xF00) {
                return -2;
            }
        }
        if (s_SpuDmaMode == SPU_DMA_READ) {
            _spu_FsetDelayR();
        } else {
            _spu_FsetDelayW();
        }
        arg = va_arg(args, u32);
        s_SpuTransferAddr = arg;
        arg = va_arg(args, u32);
        s_SpuTransferBlocks = arg / 64;
        s_SpuTransferBlocks += (arg % 64) ? 1 : 0;
        *s_SpuMadr = s_SpuTransferAddr;
        *s_SpuBcr = (s_SpuTransferBlocks << 16) | 0x10;
        if (s_SpuDmaMode == SPU_DMA_READ) {
            chcr = 0x01000200;
        } else {
            chcr = 0x01000201;
        }
        *s_SpuChcr = chcr;
        break;
    }
    return 0;
}

//! @bug The timeouts of _spu_t are ignored: when its waits give up no DMA
//! starts, but SpuWrite reports success and SpuIsTransferCompleted, told to
//! wait, never returns.
u32 _spu_Fw(u8* addr, u32 size) {
    if (!_spu_transMode) {
        _spu_t(SPU_T_SET_ADDR, _spu_tsa << _spu_mem_mode_plus);
        _spu_t(SPU_T_WRITE);
        _spu_t(SPU_T_START, addr, size);
    } else {
        _spu_FwriteByIO(addr, size);
    }
    return size;
}

u32 _spu_Fr(u8* addr, u32 size) {
    _spu_t(SPU_T_SET_ADDR, _spu_tsa << _spu_mem_mode_plus);
    _spu_t(SPU_T_READ);
    _spu_t(SPU_T_START, addr, size);
    return size;
}

void _spu_FsetRXX(s32 offset, u32 value, s32 mode) {
    if (mode == 0) {
        _spu_RXX->raw[offset] = value;
    } else {
        _spu_RXX->raw[offset] = value >> _spu_mem_mode_plus;
    }
}

s32 _spu_FsetRXXa(s32 offset, u32 unit) {
    u16 value;

    if ((_spu_mem_mode != 0) && ((unit % _spu_mem_mode_unit) != 0)) {
        unit += _spu_mem_mode_unit;
        unit &= ~_spu_mem_mode_unitM;
    }
    value = unit >> _spu_mem_mode_plus;

    switch (offset) {
    case -1:
        return value;
    case -2:
        return unit;
    default:
        _spu_RXX->raw[offset] = value;
        return unit;
    }
}

s32 _spu_FgetRXXa(s32 offset, s32 mode) {
    u16 value = _spu_RXX->raw[offset];

    if (mode == -1) {
        return value;
    }
    return value << _spu_mem_mode_plus;
}

void _spu_FsetPCR(s32 flag) {
    *s_SpuDmaControl &= ~0x70000;
    if (flag) {
        *s_SpuDmaControl |= 0x30000;
    } else {
        *s_SpuDmaControl |= 0x50000;
    }
}

static void _spu_FsetDelayW(void) {
    *s_SpuDelay = (*s_SpuDelay & 0xF0FFFFFF) | 0x20000000;
}

static void _spu_FsetDelayR(void) {
    *s_SpuDelay = (*s_SpuDelay & 0xF0FFFFFF) | 0x22000000;
}

void _spu_Fw1ts(void) {
    volatile s32 i;
    volatile s32 t;

    t = 13;
    for (i = 0; i < 60; i++) {
        t *= 13;
    }
}
