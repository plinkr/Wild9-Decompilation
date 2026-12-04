// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from psy-q-decomp src/spu/s_sca.c
// (MIT, (c) 2024 the psy-q-decomp contributors), derived from Sony's PsyQ
// libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

void SpuSetCommonAttr(SpuCommonAttr* attr) {
    u16 mvol_mode_left;
    u16 mvol_mode_right;
    u16 vol_total_left;
    u16 vol_total_right;
    u32 mask;
    s32 bSetAll;
    u16 cnt;

    vol_total_left = 0;
    vol_total_right = 0;
    mask = attr->mask;
    bSetAll = attr->mask == 0;

    if (bSetAll != 0 || mask & 1) {
        if (bSetAll != 0 || mask & 4) {
            switch (attr->mvolmode.left) {
            case 1:
                mvol_mode_left = 0x8000;
                break;
            case 2:
                mvol_mode_left = 0x9000;
                break;
            case 3:
                mvol_mode_left = 0xA000;
                break;
            case 4:
                mvol_mode_left = 0xB000;
                break;
            case 5:
                mvol_mode_left = 0xC000;
                break;
            case 6:
                mvol_mode_left = 0xD000;
                break;
            case 7:
                mvol_mode_left = 0xE000;
                break;
            case 0:
                vol_total_left = attr->mvol.left;
                mvol_mode_left = 0;
                break;
            default:
                vol_total_left = attr->mvol.left;
                mvol_mode_left = 0;
                break;
            }
        } else {
            vol_total_left = attr->mvol.left;
            mvol_mode_left = 0;
        }

        if (mvol_mode_left != 0) {
            if (attr->mvol.left >= 0x80) {
                vol_total_left = 0x7F;
            } else if (attr->mvol.left < 0) {
                vol_total_left = 0;
            } else {
                vol_total_left = attr->mvol.left;
            }
        }
        vol_total_left &= 0x7FFF;
        D_80075E68->rxx.main_vol.left = (vol_total_left) | mvol_mode_left;
    }

    if (bSetAll != 0 || mask & 2) {
        if (bSetAll != 0 || mask & 8) {
            switch (attr->mvolmode.right) {
            case 1:
                mvol_mode_right = 0x8000;
                break;
            case 2:
                mvol_mode_right = 0x9000;
                break;
            case 3:
                mvol_mode_right = 0xA000;
                break;
            case 4:
                mvol_mode_right = 0xB000;
                break;
            case 5:
                mvol_mode_right = 0xC000;
                break;
            case 6:
                mvol_mode_right = 0xD000;
                break;
            case 7:
                mvol_mode_right = 0xE000;
                break;
            case 0:
                vol_total_right = attr->mvol.right;
                mvol_mode_right = 0;
                break;
            default:
                vol_total_right = attr->mvol.right;
                mvol_mode_right = 0;
                break;
            }
        } else {
            vol_total_right = attr->mvol.right;
            mvol_mode_right = 0;
        }

        if (mvol_mode_right != 0) {
            if (attr->mvol.right >= 0x80) {
                vol_total_right = 0x7F;
            } else if (attr->mvol.right < 0) {
                vol_total_right = 0;
            } else {
                vol_total_right = attr->mvol.right;
            }
        }
        vol_total_right &= 0x7FFF;
        D_80075E68->rxx.main_vol.right = vol_total_right | mvol_mode_right;
    }

    if ((bSetAll != 0) || (mask & 0x40)) {
        D_80075E68->rxx.cd_vol.left = attr->cd.volume.left;
    }

    if ((bSetAll != 0) || (mask & 0x80)) {
        D_80075E68->rxx.cd_vol.right = attr->cd.volume.right;
    }

    if ((bSetAll != 0) || (mask & 0x400)) {
        D_80075E68->rxx.ex_vol.left = attr->ext.volume.left;
    }

    if ((bSetAll != 0) || (mask & 0x800)) {
        D_80075E68->rxx.ex_vol.right = attr->ext.volume.right;
    }

    if ((bSetAll != 0) || (mask & 0x100)) {
        if (attr->cd.reverb == 0) {
            cnt = D_80075E68->rxx.spucnt;
            cnt &= ~4;
            D_80075E68->rxx.spucnt = cnt;
        } else {
            cnt = D_80075E68->rxx.spucnt;
            cnt |= 4;
            D_80075E68->rxx.spucnt = cnt;
        }
    }

    if ((bSetAll != 0) || (mask & 0x200)) {
        if (attr->cd.mix == 0) {
            cnt = D_80075E68->rxx.spucnt;
            cnt &= ~1;
            D_80075E68->rxx.spucnt = cnt;
        } else {
            cnt = D_80075E68->rxx.spucnt;
            cnt |= 1;
            D_80075E68->rxx.spucnt = cnt;
        }
    }

    if ((bSetAll != 0) || (mask & 0x1000)) {
        if (attr->ext.reverb == 0) {
            cnt = D_80075E68->rxx.spucnt;
            cnt &= ~8;
            D_80075E68->rxx.spucnt = cnt;
        } else {
            cnt = D_80075E68->rxx.spucnt;
            cnt |= 8;
            D_80075E68->rxx.spucnt = cnt;
        }
    }

    if ((bSetAll != 0) || (mask & 0x2000)) {
        if (attr->ext.mix == 0) {
            cnt = D_80075E68->rxx.spucnt;
            cnt &= ~2;
            D_80075E68->rxx.spucnt = cnt;
        } else {
            cnt = D_80075E68->rxx.spucnt;
            cnt |= 2;
            D_80075E68->rxx.spucnt = cnt;
        }
    }
}
