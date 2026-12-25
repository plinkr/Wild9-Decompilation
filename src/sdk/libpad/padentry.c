// SPDX-License-Identifier: AGPL-3.0-or-later
// LIBPAD PADENTRY.OBJ.
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libpad_padentry_1.c and libpad_padentry_2.c (MIT,
// (c) 2026 Bash Alarmist), derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

s32 PadChkVsync(void) { return _padChkVsync(); }

void PadStartCom(void) { _padStartCom(); }

void PadStopCom(void) { _padStopCom(); }

s32 PadChkMtap(s32 port) {
    if (_padModeMtap) {
        return _padInfoDir[port >> 4].cur_id == PAD_ID_MTAP;
    }
    return 0;
}

// While a command is pending or there is no valid reply, reports a controller
// as still being identified.
s32 PadGetState(s32 port) {
    PadInfo* p = _padFuncPort2Info(port);

    if (p->cmd_queued || p->cmd_taken || ((p != p->head) && p->unk_39) ||
        (*p->rx_buf != 0)) {
        // Merging the first two cases does not match.
        switch (p->state) {
        case PadStateFindCTP1:
            return PadStateFindPad;
        case PadStateFindCTP2:
            return PadStateFindPad;
        case PadStateStable:
            return PadStateReqInfo;
        }
    }
    return p->state;
}

s32 PadInfoMode(s32 port, s32 term, s32 offs) {
    PadInfo* p = _padFuncPort2Info(port);

    switch (term) {
    case InfoModeCurID:
        return p->cur_id;
    case InfoModeCurExID:
        return p->cur_ex_id;
    case InfoModeCurExOffs:
        return p->cur_ex_offs;
    case InfoModeIdTable:
        if (offs < 0) {
            return p->id_num;
        }
        if (offs < p->id_num) {
            return p->id_table[offs];
        }
        break;
    case 100:
        return p->fail_count;
    }
    return 0;
}

s32 PadInfoAct(s32 port, s32 actno, s32 term) {
    PadInfo* p = _padFuncPort2Info(port);
    PadActInfo* act;

    if (actno < 0) {
        return p->act_num;
    }
    if (actno < p->act_num) {
        act = &p->act_table[actno];
        switch (term) {
        case InfoActFunc:
            return act->func;
        case InfoActSub:
            return act->sub;
        case InfoActSize:
            return act->size;
        case InfoActCurr:
            return act->curr;
        case InfoActSign:
            return act->sign;
        }
    }
    return 0;
}

// Returns which actuators of the controller on `port` may run together.
s32 PadInfoComb(s32 port, s32 listno, s32 offs) {
    PadInfo* p = _padFuncPort2Info(port);
    PadCombInfo* comb;

    if (listno < 0) {
        return p->comb_num;
    }
    if (listno < p->comb_num) {
        comb = &p->comb_table[listno];
        if (offs < 0) {
            return comb->num;
        }
        if (offs < comb->num) {
            return comb->list[offs];
        }
    }
    return 0;
}

// Sets where each actuator's parameter sits in the transmit buffer.
s32 PadSetActAlign(s32 port, u8* data) {
    return _padSetActAlign(_padFuncPort2Info(port), data);
}

// Switches the controller on `port` to mode `offs`. Bit 1 of `lock` changes the
// lock of its mode button and bit 0 is the new lock.
s32 PadSetMainMode(s32 port, s32 offs, s32 lock) {
    return _padSetMainMode(_padFuncPort2Info(port), offs, lock);
}

// Registers the `len` byte transmit buffer of the controller on `port`.
void PadSetAct(s32 port, u8* data, s32 len) {
    _padSetAct(_padFuncPort2Info(port), data, len);
}
