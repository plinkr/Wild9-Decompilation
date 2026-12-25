// SPDX-License-Identifier: AGPL-3.0-or-later
// LIBPAD PADPORTD.OBJ.
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libpad_padportd.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.
// The static functions named Pad* have no name in any PsyQ release: these are
// this project's.

#include "types.h"
#include "functions.h"
#include "globals.h"

static void PadDirClrInfo(PadInfo* p);
static void PadDirNextPort(s32 result);
static void PadDirClrCmdNo(PadInfo* p);
static u8 PadDirGetTxd(PadInfo* p, s32 mtap);
static void PadDirCurrLimit(PadInfo* p);
static s32 PadDirPtr2Port(PadInfo* p);
static PadInfo* PadDirPort2Info(s32 port);

static volatile PadSio* s_PadPortSio = (volatile PadSio*)0x1F801040;
static u8 s_PadRecvBuf[2][0x23];
static u8 s_PadSendBuf[2][0x23];
static PadInfo s_PadPortInfo[2];

void PadInitDirect(u8* pad1, u8* pad2) {
    PadInfo* p;
    u8* align;
    s32 i;
    s32 j;

    _padIntExec = 0;
    _padModeMtap = 0;
    _padInitDirSeq();
    _padInfoDir = s_PadPortInfo;
    _padFuncNextPort = PadDirNextPort;
    _padFuncClrInfo = PadDirClrInfo;
    _padFuncGetTxd = PadDirGetTxd;
    _padFuncCurrLimit = PadDirCurrLimit;
    _padFuncPtr2Port = PadDirPtr2Port;
    _padFuncPort2Info = PadDirPort2Info;
    _padFuncClrCmdNo = PadDirClrCmdNo;
    bzero(s_PadPortInfo, sizeof(s_PadPortInfo));
    s_PadPortInfo[0].rx_buf = pad1;
    s_PadPortInfo[1].rx_buf = pad2;
    for (i = 0, p = s_PadPortInfo; i < 2; i++, p++) {
        p->tap_info = NULL;
        p->head = p;
        p->rx_buf[0] = 0xFF;
        p->rx_buf[1] = 0;
        p->recv_buf = s_PadRecvBuf[i];
        p->send_buf = s_PadSendBuf[i];
        align = p->act_align;
        for (j = 0; j < 6; j++) {
            *align++ = 0xFF;
        }
    }
    _padSetVsyncParam();
    _padIntExec = 1;
}

static void PadDirClrInfo(PadInfo* p) {
    u8* align;
    s32 i;

    if (p->state != PadStateDiscon) {
        p->state = PadStateDiscon;
        p->seq = PAD_SEQ_NEW;
        p->cur_ex_id = 0;
        p->send_func = NULL;
        p->recv_func = NULL;
        p->id_num = 0;
        p->cur_ex_offs = 0;
        // The original clears cur_ex_id twice.
        p->cur_ex_id = 0;
        p->act_num = 0;
        p->comb_num = 0;
        p->id_table = NULL;
        p->act_table = NULL;
        p->comb_table = NULL;
        align = p->act_align;
        for (i = 0; i < 6; i++) {
            *align++ = 0xFF;
        }
    }
}

static void PadDirNextPort(s32 result) {
    PadInfo* p;
    s32 done;

    do {
        p = &s_PadPortInfo[_padSioChan];
        if (result != -9) {
            if (result == 0) {
                _padFixResult[_padSioChan] = 0;
            } else {
                _dirFailAuto(p, result);
                PadDirClrCmdNo(p);
            }
        }
        _padSioState = 0;
        s_PadPortSio->ctrl = 0;
        _padSioChan++;
        done = (_padSioChan > _padChanStop)
                   ? 1
                   : _padInitSioMode(&s_PadPortInfo[_padSioChan]);
        result = 0xFFFF;
    } while (!done);
}

static void PadDirClrCmdNo(PadInfo* p) {
    u8 cmd = p->cmd_queued;

    p->cmd_queued = 0;
    p->cmd_taken = cmd;
}

static u8 PadDirGetTxd(PadInfo* p, s32 mtap) {
    s32 n = p->send_len - 3;

    switch (p->cmd_queued) {
    case 0:
        if ((n < 6) && (p->act_enable[n] == 0)) {
            return 0;
        }
        return (n < p->act_len) ? p->act_data[n] : 0;
    case PAD_CMD_ACT_ALIGN:
        return (n < p->cmd_len) ? p->cmd_data[n] : 0xFF;
    default:
        return (n < p->cmd_len) ? p->cmd_data[n] : 0;
    }
}

// Enables the actuator bytes whose current still fits: both ports together may
// draw 60 per vertical blank.
//! @bug act_num and cur_ex_id are set before act_table, so while a controller
//! is being identified this reads through NULL. It enables nothing then, since
//! act_align is all 0xFF.
static void PadDirCurrLimit(PadInfo* p) {
    s32 i;
    s32 j;
    s32 found;
    s32 n;
    s32 mask;
    u8* align;
    u8* bp;

    bzero(p->act_enable, 6);
    if ((p->cur_ex_id != 0) && (p->act_data != NULL)) {
        n = (p->act_len < 7) ? p->act_len : 6;
        for (i = 0; i < p->act_num; i++) {
            found = 0;
            mask = (p->act_table[i].size != 0) ? 0xFF : 1;
            align = p->act_align;
            bp = p->act_data;
            for (j = 0; j < n; j++) {
                if ((*align == i) && (*bp & mask)) {
                    found = 1;
                    break;
                }
                align++;
                bp++;
            }
            if (found) {
                if (_padTotalCurr + p->act_table[i].curr <= 60) {
                    _padTotalCurr += p->act_table[i].curr;
                } else {
                    found = 0;
                }
            }
            if (found) {
                align = p->act_align;
                bp = p->act_enable;
                for (j = 0; j < n; j++) {
                    if (*align++ == i) {
                        *bp = 1;
                    }
                    bp++;
                }
            }
        }
    } else if (((p->cur_id == 4) || (p->cur_id == 5) || (p->cur_id == 7)) &&
               (p->cur_ex_id == 0) && (p->act_len >= 2)) {
        if (((p->act_data[0] & 0xC0) == 0x40) && (p->act_data[1] & 1) &&
            (_padTotalCurr + 10 <= 60)) {
            p->act_enable[0] = p->act_enable[1] = 1;
            _padTotalCurr += 10;
        }
    } else if (p->cur_id == 3) {
        p->act_enable[0] = 1;
    } else if (p->cur_ex_id == 0) {
        for (j = 0; j < 6; j++) {
            p->act_enable[j] = 1;
        }
    }
}

// Numbers the ports 0x10 and 0x20, where PadDirPort2Info takes 0 and 0x10.
// Nothing calls it.
static s32 PadDirPtr2Port(PadInfo* p) {
    s32 i;

    for (i = 0; i < 2; i++) {
        if (p == &s_PadPortInfo[i]) {
            return (i + 1) << 4;
        }
    }
    return 0xFF;
}

static PadInfo* PadDirPort2Info(s32 port) {
    PadInfo* p = s_PadPortInfo;

    if (port & 0xF0) {
        p++;
    }
    return p;
}
