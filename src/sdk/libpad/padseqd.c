// SPDX-License-Identifier: AGPL-3.0-or-later
// LIBPAD PADSEQD.OBJ.
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libpad_padseqd.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.
// The static functions named Pad* have no name in any PsyQ release: these are
// this project's.

#include "types.h"
#include "functions.h"
#include "globals.h"

static s32 PadDirSendAuto(PadInfo* p);
static void PadDirRecvAuto(PadInfo* p);
static s32 PadDirChkEng(PadInfo* p);

void _padInitDirSeq(void) {
    _padFuncSendAuto = PadDirSendAuto;
    _padFuncChkEng = PadDirChkEng;
    _padFuncRecvAuto = PadDirRecvAuto;
}

static s32 PadDirSendAuto(PadInfo* p) {
    if (*p->recv_buf == PAD_REPLY_CONFIG) {
        if (p->cur_id == 0) {
            _padCmdParaMode(p, 0);
            return 0;
        }
        if (p->seq == PAD_SEQ_DONE) {
            _padCmdParaMode(p, 0);
            return 0;
        }
        if (p->state == PadStateFindCTP1) {
            _padFuncClrInfo(p);
        }
    }
    switch (p->seq) {
    case PAD_SEQ_NEW:
        break;
    case PAD_SEQ_ENTER:
        _padCmdParaMode(p, 1);
        break;
    case PAD_SEQ_LEAVE:
        _padCmdParaMode(p, 0);
        break;
    case PAD_SEQ_DONE:
        break;
    default:
        if (p->send_func != NULL) {
            p->send_func(p);
        } else {
            _padSendAtLoadInfo(p);
        }
        break;
    }
    return 0;
}

static void PadDirRecvAuto(PadInfo* p) {
    u8 old_id;
    s32 i;

    if ((*p->recv_buf & 0xF0) == 0) {
        p->rx_buf[0] = 0xFF;
        p->rx_buf[1] = 0;
        p->cur_id = 0;
        p->rx_len = 0;
        _padFuncClrInfo(p);
        return;
    }
    old_id = p->cur_id;
    p->cur_id = *p->recv_buf >> 4;
    if (p->cur_id == 0xF) {
        p->cur_id = old_id;
    } else {
        p->rx_buf[0] = 0;
        p->rx_buf[1] = *p->recv_buf;
        p->rx_len = p->recv_len;
        for (i = 2; i < p->recv_len; i++) {
            p->rx_buf[i] = p->recv_buf[i];
        }
    }
    if (((p->recv_buf[1] == 0) &&
         ((p->seq != PAD_SEQ_ENTER) || (p->send_func != NULL)) &&
         (p->unk_50 == 0)) ||
        (p->cur_id != old_id)) {
        _padFuncClrInfo(p);
    }
    p->retry = 0;
    if (p->seq == PAD_SEQ_DONE) {
        return;
    }
    if ((p->seq != PAD_SEQ_NEW) && (p->cmd_queued == 0)) {
        return;
    }
    if ((p->seq >= 2) && (p->seq < PAD_SEQ_LEAVE) &&
        (*p->recv_buf != PAD_REPLY_CONFIG)) {
        _padFuncClrInfo(p);
        return;
    }
    switch (p->seq) {
    case PAD_SEQ_NEW:
        p->state = PadStateFindPad;
        p->seq++;
        break;
    case PAD_SEQ_ENTER:
        p->index = 0;
        p->seq++;
        break;
    case PAD_SEQ_LEAVE:
        p->seq = PAD_SEQ_DONE;
        break;
    default:
        if (p->recv_func != NULL) {
            p->seq += p->recv_func(p);
        } else {
            p->seq += _padRecvAtLoadInfo(p);
        }
        break;
    }
}

// Handles a failed transfer on a direct port. A new controller is dropped at
// once, one that never entered the configuration mode is kept as having none
// after 12 failures in a row, and any other is dropped after 12.
void _dirFailAuto(PadInfo* p, s32 result) {
    p->fail_count++;
    switch (p->seq) {
    case PAD_SEQ_NEW:
        break;
    case PAD_SEQ_ENTER:
        if (p->retry < 11) {
            p->retry++;
        } else {
            p->state = PadStateFindCTP1;
            p->seq = PAD_SEQ_DONE;
        }
        return;
    default:
        if (p->retry < 11) {
            p->retry++;
            return;
        }
        if (p->state != PadStateDiscon) {
            _padFuncClrInfo(p);
        }
        break;
    }
    if (*p->recv_buf != PAD_REPLY_CONFIG) {
        p->rx_buf[0] = 0xFF;
        p->rx_buf[1] = 0;
        p->cur_id = 0;
        p->rx_len = 0;
    }
}

static s32 PadDirChkEng(PadInfo* p) {
    if ((p->cur_ex_id == 0) || (p->seq != PAD_SEQ_DONE)) {
        return 1;
    }
    return 0;
}
