// SPDX-License-Identifier: AGPL-3.0-or-later
// LIBPAD PADCMD.OBJ.
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libpad_padcmd.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.
// The static functions named Pad* have no name in any PsyQ release: these are
// this project's.

#include "types.h"
#include "functions.h"
#include "globals.h"

static void PadSendLoadTables(PadInfo* p);
static s32 PadRecvLoadTables(PadInfo* p);
static void PadSendActAlign(PadInfo* p);
static s32 PadRecvActAlign(PadInfo* p);
static void PadSendMainMode(PadInfo* p);
static s32 PadRecvMainMode(PadInfo* p);
static void PadCmdLoadCounts(PadInfo* p);
static void PadCmdLoadId(PadInfo* p, s32 offs);
static void PadCmdLoadAct(PadInfo* p, s32 actno);
static void PadCmdLoadComb(PadInfo* p, s32 combno);
static void PadCmdLoadCombRest(PadInfo* p);

// Where the next byte of a combination list goes.
//! @bug Both ports share it: if both load a list longer than 3 bytes at once,
//! one gets bytes of the other's.
static u8* s_PadCombPtr;

void _padSetAct(PadInfo* p, u8* data, s32 len) {
    p->act_data = data;
    p->act_len = len;
}

void _padSetCmd(PadInfo* p, s32 cmd, u8* data, s32 len) {
    p->cmd_queued = cmd;
    p->cmd_data = data;
    p->cmd_len = len;
}

// Send step of the sequence that reads a new controller's counts.
void _padSendAtLoadInfo(PadInfo* p) {
    switch (p->seq) {
    case 2:
        PadCmdLoadCounts(p);
        break;
    case 3:
        PadCmdLoadId(p, p->cur_ex_offs);
        break;
    case 4:
        PadCmdLoadComb(p, p->index);
        break;
    }
}

// Receive step of the sequence that reads a new controller's counts.
s32 _padRecvAtLoadInfo(PadInfo* p) {
    switch (p->seq) {
    case 2:
        if (p->recv_buf[7] != 0) {
            return 0;
        }
        if ((p->id_num == p->recv_buf[3]) &&
            (p->cur_ex_offs == p->recv_buf[4]) &&
            (p->act_num == p->recv_buf[5]) && (p->comb_num == p->recv_buf[6])) {
            p->prev_reply = 0;
        } else {
            p->prev_reply = 0xFFFF;
        }
        p->id_num = p->recv_buf[3];
        p->cur_ex_offs = p->recv_buf[4];
        p->cur_ex_id = 0;
        p->act_num = p->recv_buf[5];
        p->comb_num = p->recv_buf[6];
        p->comb_size = 0;
        if (p->prev_reply != 0) {
            return 0;
        }
        p->unk_eb = 0;
        break;
    case 3:
        if ((p->recv_buf[2] != 0) || (p->recv_buf[3] != 0)) {
            return 0;
        }
        p->cur_ex_id = (p->recv_buf[4] << 8) + p->recv_buf[5];
        if (p->prev_reply != p->cur_ex_id) {
            p->prev_reply = p->cur_ex_id;
            return 0;
        }
        p->prev_reply = 0xFFFF;
        p->unk_eb = 0;
        p->index = 0;
        break;
    case 4:
        if ((p->recv_buf[2] != 0) || (p->recv_buf[3] != 0)) {
            return 0;
        }
        p->comb_size += sizeof(PadCombInfo) + ((p->recv_buf[4] + 3) & ~3);
        p->index++;
        if (p->index < p->comb_num) {
            return 0;
        }
        if (_padGetActSize(p) > 0x80) {
            _padFuncClrInfo(p);
            p->seq = PAD_SEQ_LEAVE;
            p->state = PadStateFindCTP1;
        } else {
            if (p->prev_reply != p->comb_size) {
                p->prev_reply = p->comb_size;
                p->index = 0;
                p->comb_size = 0;
                return 0;
            }
            p->prev_reply = 0;
            p->unk_eb = 0;
            p->seq = PAD_SEQ_DONE;
            _padLoadActInfo(p, p->info_buf);
            p->seq = 2;
        }
        return 0;
    }
    return 1;
}

// Returns the bytes the controller's ID, actuator and combination tables need.
s32 _padGetActSize(PadInfo* p) {
    return 4 + ((p->id_num + 1) >> 1) * 4 +
           ((p->act_num * sizeof(PadActInfo) + 3) >> 2) * 4 + p->comb_size;
}

// Starts the sequence that loads the controller's tables into `buf`.
s32 _padLoadActInfo(PadInfo* p, u8* buf) {
    u16* id;
    PadActInfo* act;

    if ((buf == NULL) || (p->act_table != NULL) || _padFuncChkEng(p)) {
        return 0;
    }
    p->state = PadStateReqInfo;
    id = (u16*)((((s32)buf + 3) >> 2) << 2);
    p->id_table = id;
    p->seq = PAD_SEQ_ENTER;
    p->send_func = PadSendLoadTables;
    p->recv_func = PadRecvLoadTables;
    p->index = 0;
    act = (PadActInfo*)((u32*)id + ((p->id_num + 1) >> 1));
    p->act_table = act;
    p->comb_table =
        (PadCombInfo*)((u32*)act +
                       ((p->act_num * sizeof(PadActInfo) + 3) >> 2));
    return 1;
}

static void PadSendLoadTables(PadInfo* p) {
    switch (p->seq) {
    case 2:
        PadCmdLoadId(p, p->index);
        break;
    case 3:
        PadCmdLoadAct(p, p->index);
        break;
    case 4:
        if (p->count == 0) {
            PadCmdLoadComb(p, p->index);
        } else {
            PadCmdLoadCombRest(p);
        }
        break;
    }
}

static s32 PadRecvLoadTables(PadInfo* p) {
    PadActInfo* act;
    PadCombInfo* comb;
    u8* src;
    s32 sub_sign;
    // Not s32, with which GCC compiles `n-- != 0` differently.
    int n;

    switch (p->seq) {
    case 2:
        if ((p->recv_buf[2] != 0) || (p->recv_buf[3] != 0)) {
            return 0;
        }
        p->id_table[p->index] = (p->recv_buf[4] << 8) + p->recv_buf[5];
        if (p->prev_reply != p->id_table[p->index]) {
            p->prev_reply = p->id_table[p->index];
            return 0;
        }
        p->prev_reply = 0;
        p->unk_eb = 0;
        if (++p->index < p->id_num) {
            return 0;
        }
        p->index = 0;
        break;
    case 3:
        if ((p->recv_buf[2] != 0) || (p->recv_buf[3] != 0)) {
            return 0;
        }
        act = &p->act_table[p->index];
        // The sub byte goes through an int for its sign bit, as in the
        // update below: the ROM reloads it and takes the bit with sra.
        if ((act->func == p->recv_buf[4]) &&
            (act->sub == (p->recv_buf[5] & 0x7F)) &&
            (act->size == p->recv_buf[6]) && (act->curr == p->recv_buf[7]) &&
            (act->sign == (sub_sign = p->recv_buf[5]) >> 7)) {
            p->prev_reply = 0;
        } else {
            p->prev_reply = 0xFFFF;
        }
        act->func = p->recv_buf[4];
        act->sub = p->recv_buf[5] & 0x7F;
        act->size = p->recv_buf[6];
        act->curr = p->recv_buf[7];
        sub_sign = p->recv_buf[5];
        act->sign = sub_sign >> 7;
        if (p->prev_reply != 0) {
            return 0;
        }
        p->unk_eb = 0;
        if (++p->index < p->act_num) {
            return 0;
        }
        p->index = 0;
        p->count = 0;
        break;
    case 4:
        if (p->recv_buf[2] != 0) {
            p->count = 0;
            return 0;
        }
        comb = &p->comb_table[p->index];
        if (p->count == 0) {
            p->count = p->recv_buf[4];
            comb->num = p->count;
            src = p->recv_buf + 5;
            n = 3;
            if (p->index == 0) {
                s_PadCombPtr = comb->list = (u8*)&p->comb_table[p->comb_num];
            } else {
                s_PadCombPtr = comb->list =
                    comb[-1].list + ((comb[-1].num + 3) & ~3);
            }
        } else {
            n = 5;
            src = p->recv_buf + 3;
        }
        while (n-- != 0) {
            if (p->count == 0) {
                break;
            }
            if (s_PadCombPtr >= p->info_buf + sizeof(p->info_buf)) {
                p->index = 0;
                p->count = 0;
                return 0;
            }
            if (*s_PadCombPtr != *src) {
                p->prev_reply = 0xFFFF;
            }
            *s_PadCombPtr++ = *src++;
            p->count--;
        }
        if (p->count != 0) {
            return 0;
        }
        if (p->prev_reply != 0) {
            p->prev_reply = 0;
            p->count = 0;
            return 0;
        }
        if (++p->index >= p->comb_num) {
            p->state = PadStateStable;
            p->seq = PAD_SEQ_LEAVE;
            p->unk_eb = 0;
            return 0;
        }
        p->count = 0;
        p->unk_eb = 0;
        return 0;
    }
    return 1;
}

// Starts the sequence that sends the six actuator alignment bytes.
s32 _padSetActAlign(PadInfo* p, u8* data) {
    if (_padFuncChkEng(p)) {
        return 0;
    }
    p->seq = PAD_SEQ_ENTER;
    p->send_func = PadSendActAlign;
    p->align_data = data;
    p->recv_func = PadRecvActAlign;
    return 1;
}

static void PadSendActAlign(PadInfo* p) {
    p->cmd_queued = PAD_CMD_ACT_ALIGN;
    p->cmd_data = p->align_data;
    p->cmd_len = 6;
}

// Keeps in act_align the bytes that drive an actuator with all the bytes it
// needs.
//! @bug A byte that names no actuator keeps the value of the alignment set
//! before, so an actuator taken off a byte still counts as driven by it. The
//! game only ever sets one alignment.
static s32 PadRecvActAlign(PadInfo* p) {
    s32 i;
    s32 j;
    s32 n;
    s32 size;
    u8* a;

    for (i = 0; i < p->act_num; i++) {
        a = p->align_data;
        n = 0;
        for (j = 0; j < 6; j++) {
            if (*a++ == i) {
                n++;
            }
        }
        size = p->act_table[i].size;
        a = p->align_data;
        if (size == 0) {
            size = 1;
        }
        for (j = 0; j < 6; j++) {
            if (*a++ == i) {
                if (n < size) {
                    p->act_align[j] = 0xFF;
                    n--;
                } else {
                    p->act_align[j] = i;
                }
            }
        }
    }
    p->seq = PAD_SEQ_LEAVE;
    return 0;
}

s32 _padSetMainMode(PadInfo* p, u8 offs, u8 lock) {
    if (_padFuncChkEng(p)) {
        return 0;
    }
    p->seq = PAD_SEQ_ENTER;
    p->send_func = PadSendMainMode;
    p->recv_func = PadRecvMainMode;
    p->mode_offs = offs;
    p->mode_lock = lock;
    p->mode_same = offs == p->cur_ex_offs;
    return 1;
}

static void PadSendMainMode(PadInfo* p) {
    switch (p->seq) {
    case 2:
        p->cmd_queued = PAD_CMD_MODE;
        p->cmd_data = &p->mode_offs;
        p->cmd_len = 2;
        break;
    case 3:
        p->cmd_queued = PAD_CMD_ACT_ALIGN;
        p->cmd_data = p->act_align;
        p->cmd_len = 6;
        break;
    }
}

static s32 PadRecvMainMode(PadInfo* p) {
    if (p->mode_same) {
        if (p->seq == 2) {
            return 1;
        }
        p->seq = PAD_SEQ_LEAVE;
    } else {
        _padFuncClrInfo(p);
    }
    return 0;
}

void _padCmdParaMode(PadInfo* p, s32 mode) {
    p->cmd_param = mode;
    p->cmd_queued = PAD_CMD_CONFIG;
    p->cmd_data = &p->cmd_param;
    p->cmd_len = 1;
}

static void PadCmdLoadCounts(PadInfo* p) {
    p->cmd_queued = PAD_CMD_COUNTS;
    p->cmd_data = NULL;
    p->cmd_len = 0;
}

static void PadCmdLoadId(PadInfo* p, s32 offs) {
    p->cmd_param = offs;
    p->cmd_queued = PAD_CMD_ID;
    p->cmd_data = &p->cmd_param;
    p->cmd_len = 1;
}

static void PadCmdLoadAct(PadInfo* p, s32 actno) {
    p->cmd_param = actno;
    p->cmd_queued = PAD_CMD_ACT;
    p->cmd_data = &p->cmd_param;
    p->cmd_len = 1;
}

static void PadCmdLoadComb(PadInfo* p, s32 combno) {
    p->cmd_param = combno;
    p->cmd_queued = PAD_CMD_COMB;
    p->cmd_data = &p->cmd_param;
    p->cmd_len = 1;
}

static void PadCmdLoadCombRest(PadInfo* p) {
    p->cmd_queued = PAD_CMD_COMB_REST;
    p->cmd_data = NULL;
    p->cmd_len = 0;
}
