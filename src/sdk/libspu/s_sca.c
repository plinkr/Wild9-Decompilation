// SPDX-License-Identifier: AGPL-3.0-or-later
// LIBSPU S_SCA.OBJ.
// Ported from psy-q-decomp src/spu/s_sca.c (MIT, (c) 2024 the psy-q-decomp
// contributors), derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

void SpuSetCommonAttr(SpuCommonAttr* attr) {
    u16 modeLeft;
    u16 modeRight;
    u16 volLeft = 0;
    u16 volRight = 0;
    u32 mask;
    s32 all;
    u16 cnt;

    mask = attr->mask;
    all = mask == 0;

    if (all || (mask & SPU_COMMON_MVOLL)) {
        if (all || (mask & SPU_COMMON_MVOLMODEL)) {
            switch (attr->mvolmode.left) {
            case SPU_VOICE_LINEARIncN:
                modeLeft = 0x8000;
                break;
            case SPU_VOICE_LINEARIncR:
                modeLeft = 0x9000;
                break;
            case SPU_VOICE_LINEARDecN:
                modeLeft = 0xA000;
                break;
            case SPU_VOICE_LINEARDecR:
                modeLeft = 0xB000;
                break;
            case SPU_VOICE_EXPIncN:
                modeLeft = 0xC000;
                break;
            case SPU_VOICE_EXPIncR:
                modeLeft = 0xD000;
                break;
            case SPU_VOICE_EXPDec:
                modeLeft = 0xE000;
                break;
            // Merged with the default case, the code differs.
            case SPU_VOICE_DIRECT:
                volLeft = attr->mvol.left;
                modeLeft = 0;
                break;
            default:
                volLeft = attr->mvol.left;
                modeLeft = 0;
                break;
            }
        } else {
            volLeft = attr->mvol.left;
            modeLeft = 0;
        }

        if (modeLeft != 0) {
            if (attr->mvol.left >= 0x80) {
                volLeft = 0x7F;
            } else if (attr->mvol.left < 0) {
                volLeft = 0;
            } else {
                volLeft = attr->mvol.left;
            }
        }
        volLeft &= 0x7FFF;
        _spu_RXX->rxx.main_vol.left = volLeft | modeLeft;
    }

    if (all || (mask & SPU_COMMON_MVOLR)) {
        if (all || (mask & SPU_COMMON_MVOLMODER)) {
            switch (attr->mvolmode.right) {
            case SPU_VOICE_LINEARIncN:
                modeRight = 0x8000;
                break;
            case SPU_VOICE_LINEARIncR:
                modeRight = 0x9000;
                break;
            case SPU_VOICE_LINEARDecN:
                modeRight = 0xA000;
                break;
            case SPU_VOICE_LINEARDecR:
                modeRight = 0xB000;
                break;
            case SPU_VOICE_EXPIncN:
                modeRight = 0xC000;
                break;
            case SPU_VOICE_EXPIncR:
                modeRight = 0xD000;
                break;
            case SPU_VOICE_EXPDec:
                modeRight = 0xE000;
                break;
            case SPU_VOICE_DIRECT:
                volRight = attr->mvol.right;
                modeRight = 0;
                break;
            default:
                volRight = attr->mvol.right;
                modeRight = 0;
                break;
            }
        } else {
            volRight = attr->mvol.right;
            modeRight = 0;
        }

        if (modeRight != 0) {
            if (attr->mvol.right >= 0x80) {
                volRight = 0x7F;
            } else if (attr->mvol.right < 0) {
                volRight = 0;
            } else {
                volRight = attr->mvol.right;
            }
        }
        volRight &= 0x7FFF;
        _spu_RXX->rxx.main_vol.right = volRight | modeRight;
    }

    if (all || (mask & SPU_COMMON_CDVOLL)) {
        _spu_RXX->rxx.cd_vol.left = attr->cd.volume.left;
    }

    if (all || (mask & SPU_COMMON_CDVOLR)) {
        _spu_RXX->rxx.cd_vol.right = attr->cd.volume.right;
    }

    if (all || (mask & SPU_COMMON_EXTVOLL)) {
        _spu_RXX->rxx.ex_vol.left = attr->ext.volume.left;
    }

    if (all || (mask & SPU_COMMON_EXTVOLR)) {
        _spu_RXX->rxx.ex_vol.right = attr->ext.volume.right;
    }

    if (all || (mask & SPU_COMMON_CDREV)) {
        if (!attr->cd.reverb) {
            cnt = _spu_RXX->rxx.spucnt;
            cnt &= ~4;
            _spu_RXX->rxx.spucnt = cnt;
        } else {
            cnt = _spu_RXX->rxx.spucnt;
            cnt |= 4;
            _spu_RXX->rxx.spucnt = cnt;
        }
    }

    if (all || (mask & SPU_COMMON_CDMIX)) {
        if (!attr->cd.mix) {
            cnt = _spu_RXX->rxx.spucnt;
            cnt &= ~1;
            _spu_RXX->rxx.spucnt = cnt;
        } else {
            cnt = _spu_RXX->rxx.spucnt;
            cnt |= 1;
            _spu_RXX->rxx.spucnt = cnt;
        }
    }

    if (all || (mask & SPU_COMMON_EXTREV)) {
        if (!attr->ext.reverb) {
            cnt = _spu_RXX->rxx.spucnt;
            cnt &= ~8;
            _spu_RXX->rxx.spucnt = cnt;
        } else {
            cnt = _spu_RXX->rxx.spucnt;
            cnt |= 8;
            _spu_RXX->rxx.spucnt = cnt;
        }
    }

    if (all || (mask & SPU_COMMON_EXTMIX)) {
        if (!attr->ext.mix) {
            cnt = _spu_RXX->rxx.spucnt;
            cnt &= ~2;
            _spu_RXX->rxx.spucnt = cnt;
        } else {
            cnt = _spu_RXX->rxx.spucnt;
            cnt |= 2;
            _spu_RXX->rxx.spucnt = cnt;
        }
    }
}
