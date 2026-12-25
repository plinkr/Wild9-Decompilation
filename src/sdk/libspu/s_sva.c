// SPDX-License-Identifier: AGPL-3.0-or-later
// LIBSPU S_SVA.OBJ.
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libspu_s_sva.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

void SpuSetVoiceAttr(SpuVoiceAttr* arg) {
    s32 voice;
    s32 ch;
    u32 mask = arg->mask;
    s32 all = mask == 0;
    u32 vol;
    u32 mode;
    u32 amode;
    u16 adsr;

    for (voice = 0; voice < 24; voice++) {
        if (!(arg->voice & (1 << voice))) {
            continue;
        }
        ch = voice * 8;
        if (all || (mask & SPU_VOICE_PITCH)) {
            _spu_RXX->raw[ch + 2] = arg->pitch;
        }
        if (all || (mask & SPU_VOICE_SAMPLE_NOTE)) {
            _spu_voice_centerNote[voice] = arg->sample_note;
        }
        if (all || (mask & SPU_VOICE_NOTE)) {
            _spu_RXX->raw[ch + 2] = _spu_note2pitch(
                _spu_voice_centerNote[voice] >> 8,
                _spu_voice_centerNote[voice] & 0xFF, arg->note >> 8,
                arg->note & 0xFF);
        }
        if (all || (mask & SPU_VOICE_VOLL)) {
            vol = arg->volume.left & 0x7FFF;
            mode = 0;
            if (all || (mask & SPU_VOICE_VOLMODEL)) {
                switch (arg->volmode.left) {
                case SPU_VOICE_LINEARIncN:
                    mode = 0x8000;
                    break;
                case SPU_VOICE_LINEARIncR:
                    mode = 0x9000;
                    break;
                case SPU_VOICE_LINEARDecN:
                    mode = 0xA000;
                    break;
                case SPU_VOICE_LINEARDecR:
                    mode = 0xB000;
                    break;
                case SPU_VOICE_EXPIncN:
                    mode = 0xC000;
                    break;
                case SPU_VOICE_EXPIncR:
                    mode = 0xD000;
                    break;
                case SPU_VOICE_EXPDec:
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
            _spu_RXX->raw[ch] = vol | mode;
        }
        if (all || (mask & SPU_VOICE_VOLR)) {
            vol = arg->volume.right & 0x7FFF;
            mode = 0;
            if (all || (mask & SPU_VOICE_VOLMODER)) {
                switch (arg->volmode.right) {
                case SPU_VOICE_LINEARIncN:
                    mode = 0x8000;
                    break;
                case SPU_VOICE_LINEARIncR:
                    mode = 0x9000;
                    break;
                case SPU_VOICE_LINEARDecN:
                    mode = 0xA000;
                    break;
                case SPU_VOICE_LINEARDecR:
                    mode = 0xB000;
                    break;
                case SPU_VOICE_EXPIncN:
                    mode = 0xC000;
                    break;
                case SPU_VOICE_EXPIncR:
                    mode = 0xD000;
                    break;
                case SPU_VOICE_EXPDec:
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
            _spu_RXX->raw[ch + 1] = vol | mode;
        }
        if (all || (mask & SPU_VOICE_WDSA)) {
            _spu_FsetRXXa(ch | 3, arg->addr);
        }
        if (all || (mask & SPU_VOICE_LSAX)) {
            _spu_FsetRXXa(ch | 7, arg->loop_addr);
        }
        if (all || (mask & SPU_VOICE_ADSR_ADSR1)) {
            _spu_RXX->raw[ch + 4] = arg->adsr1;
        }
        if (all || (mask & SPU_VOICE_ADSR_ADSR2)) {
            _spu_RXX->raw[ch + 5] = arg->adsr2;
        }
        if (all || (mask & SPU_VOICE_ADSR_AR)) {
            vol = arg->ar;
            if (vol >= 0x80) {
                vol = 0x7F;
            }
            amode = 0;
            if (all || (mask & SPU_VOICE_ADSR_AMODE)) {
                if (arg->a_mode == SPU_VOICE_EXPIncN) {
                    amode = 0x80;
                }
            }
            adsr = _spu_RXX->raw[ch + 4];
            _spu_RXX->raw[ch + 4] = (adsr & 0xFF) | ((vol | amode) << 8);
        }
        if (all || (mask & SPU_VOICE_ADSR_DR)) {
            vol = arg->dr;
            if (vol >= 0x10) {
                vol = 0xF;
            }
            adsr = _spu_RXX->raw[ch + 4];
            _spu_RXX->raw[ch + 4] = (adsr & 0xFF0F) | (vol << 4);
        }
        if (all || (mask & SPU_VOICE_ADSR_SR)) {
            vol = arg->sr;
            if (vol >= 0x80) {
                vol = 0x7F;
            }
            amode = 0x100;
            if (all || (mask & SPU_VOICE_ADSR_SMODE)) {
                switch (arg->s_mode) {
                case SPU_VOICE_LINEARIncN:
                    amode = 0;
                    break;
                case SPU_VOICE_EXPIncN:
                    amode = 0x200;
                    break;
                case SPU_VOICE_EXPDec:
                    amode = 0x300;
                    break;
                }
            }
            adsr = _spu_RXX->raw[ch + 5];
            _spu_RXX->raw[ch + 5] = (adsr & 0x3F) | ((vol | amode) << 6);
        }
        if (all || (mask & SPU_VOICE_ADSR_RR)) {
            vol = arg->rr;
            if (vol >= 0x20) {
                vol = 0x1F;
            }
            amode = 0;
            if (all || (mask & SPU_VOICE_ADSR_RMODE)) {
                switch (arg->r_mode) {
                case SPU_VOICE_LINEARDecN:
                    amode = 0;
                    break;
                case SPU_VOICE_EXPDec:
                    amode = 0x20;
                    break;
                }
            }
            adsr = _spu_RXX->raw[ch + 5];
            _spu_RXX->raw[ch + 5] = (adsr & 0xFFC0) | (vol | amode);
        }
        if (all || (mask & SPU_VOICE_ADSR_SL)) {
            vol = arg->sl;
            if (vol >= 0x10) {
                vol = 0xF;
            }
            adsr = _spu_RXX->raw[ch + 4];
            _spu_RXX->raw[ch + 4] = (adsr & 0xFFF0) | vol;
        }
    }
    spu_short_delay();
}
