// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libspu_s_sva.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

void SpuSetVoiceAttr(SpuVoiceAttr* arg) {
    s32 voice;
    s32 ch;
    u32 mask;
    s32 all;
    u32 vol;
    u32 mode;
    u32 amode;
    u16 adsr;

    mask = arg->mask;
    all = mask == 0;
    for (voice = 0; voice < 24; voice++) {
        if ((arg->voice & (1 << voice)) == 0) {
            continue;
        }
        ch = voice * 8;
        if (all || (mask & 0x10)) {
            D_80075E68->raw[ch + 2] = arg->pitch;
        }
        if (all || (mask & 0x40)) {
            D_80075E24[voice] = arg->sample_note;
        }
        if (all || (mask & 0x20)) {
            D_80075E68->raw[ch + 2] = _spu_note2pitch(
                D_80075E24[voice] >> 8, D_80075E24[voice] & 0xFF,
                arg->note >> 8, arg->note & 0xFF);
        }
        if (all || (mask & 0x1)) {
            vol = arg->volume.left & 0x7FFF;
            mode = 0;
            if (all || (mask & 0x4)) {
                switch (arg->volmode.left) {
                case 1:
                    mode = 0x8000;
                    break;
                case 2:
                    mode = 0x9000;
                    break;
                case 3:
                    mode = 0xA000;
                    break;
                case 4:
                    mode = 0xB000;
                    break;
                case 5:
                    mode = 0xC000;
                    break;
                case 6:
                    mode = 0xD000;
                    break;
                case 7:
                    mode = 0xE000;
                    break;
                }
            }
            if (mode) {
                if (arg->volume.left >= 0x80) {
                    vol = 0x7F;
                } else if (arg->volume.left < 0) {
                    vol = 0;
                }
            }
            D_80075E68->raw[ch] = vol | mode;
        }
        if (all || (mask & 0x2)) {
            vol = arg->volume.right & 0x7FFF;
            mode = 0;
            if (all || (mask & 0x8)) {
                switch (arg->volmode.right) {
                case 1:
                    mode = 0x8000;
                    break;
                case 2:
                    mode = 0x9000;
                    break;
                case 3:
                    mode = 0xA000;
                    break;
                case 4:
                    mode = 0xB000;
                    break;
                case 5:
                    mode = 0xC000;
                    break;
                case 6:
                    mode = 0xD000;
                    break;
                case 7:
                    mode = 0xE000;
                    break;
                }
            }
            if (mode) {
                if (arg->volume.right >= 0x80) {
                    vol = 0x7F;
                } else if (arg->volume.right < 0) {
                    vol = 0;
                }
            }
            D_80075E68->raw[ch + 1] = vol | mode;
        }
        if (all || (mask & 0x80)) {
            _spu_FsetRXXa(ch | 3, arg->addr);
        }
        if (all || (mask & 0x10000)) {
            _spu_FsetRXXa(ch | 7, arg->loop_addr);
        }
        if (all || (mask & 0x20000)) {
            D_80075E68->raw[ch + 4] = arg->adsr1;
        }
        if (all || (mask & 0x40000)) {
            D_80075E68->raw[ch + 5] = arg->adsr2;
        }
        if (all || (mask & 0x800)) {
            vol = arg->ar;
            if (vol >= 0x80) {
                vol = 0x7F;
            }
            amode = 0;
            if (all || (mask & 0x100)) {
                if (arg->a_mode == 5) {
                    amode = 0x80;
                }
            }
            adsr = D_80075E68->raw[ch + 4];
            D_80075E68->raw[ch + 4] = (adsr & 0xFF) | ((vol | amode) << 8);
        }
        if (all || (mask & 0x1000)) {
            vol = arg->dr;
            if (vol >= 0x10) {
                vol = 0xF;
            }
            adsr = D_80075E68->raw[ch + 4];
            D_80075E68->raw[ch + 4] = (adsr & 0xFF0F) | (vol << 4);
        }
        if (all || (mask & 0x2000)) {
            vol = arg->sr;
            if (vol >= 0x80) {
                vol = 0x7F;
            }
            amode = 0x100;
            if (all || (mask & 0x200)) {
                switch (arg->s_mode) {
                case 1:
                    amode = 0;
                    break;
                case 5:
                    amode = 0x200;
                    break;
                case 7:
                    amode = 0x300;
                    break;
                }
            }
            adsr = D_80075E68->raw[ch + 5];
            D_80075E68->raw[ch + 5] = (adsr & 0x3F) | ((vol | amode) << 6);
        }
        if (all || (mask & 0x4000)) {
            vol = arg->rr;
            if (vol >= 0x20) {
                vol = 0x1F;
            }
            amode = 0;
            if (all || (mask & 0x400)) {
                switch (arg->r_mode) {
                case 3:
                    amode = 0;
                    break;
                case 7:
                    amode = 0x20;
                    break;
                }
            }
            adsr = D_80075E68->raw[ch + 5];
            D_80075E68->raw[ch + 5] = (adsr & 0xFFC0) | (vol | amode);
        }
        if (all || (mask & 0x8000)) {
            vol = arg->sl;
            if (vol >= 0x10) {
                vol = 0xF;
            }
            adsr = D_80075E68->raw[ch + 4];
            D_80075E68->raw[ch + 4] = (adsr & 0xFFF0) | vol;
        }
    }
    spu_short_delay();
}
