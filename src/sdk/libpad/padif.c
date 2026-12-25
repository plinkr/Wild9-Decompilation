// SPDX-License-Identifier: AGPL-3.0-or-later
// LIBPAD PADIF.OBJ.
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libpad_padif.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.
// PadStepCheck and PadStepData differ from PsyQ 4.5's, whose step 3 tests
// _padModeMtap, keeps in a static whether a multitap answers and calls
// _padFuncCurrLimit before it sends.
// The static functions named Pad* have no name in any PsyQ release: these are
// this project's.

#include "types.h"
#include "functions.h"
#include "globals.h"

static s32 PadStepAddress(PadInfo* p);
static s32 PadStepCommand(PadInfo* p);
static s32 PadStepId(PadInfo* p);
static s32 PadStepCheck(PadInfo* p);
static s32 PadStepData(PadInfo* p);

static s32 s_PadBytesLeft = 0;
static volatile PadSio* s_PadIfSio = (volatile PadSio*)0x1F801040;
// Set when _padFuncSendAuto wants the four records of a multitap served too.
static s32 s_PadSendTaps = 0;

// The steps of a transfer, by _padSioState.
s32 (*padIntFunc[])(PadInfo*) = {
    PadStepAddress, PadStepCommand, PadStepId, PadStepCheck, PadStepData,
};

static s32 PadStepAddress(PadInfo* p) {
    s_PadSendTaps = _padFuncSendAuto(p);
    p->recv_buf[0] = 0;
    return _padSioRW(p, -2);
}

static s32 PadStepCommand(PadInfo* p) {
    if ((_padSioChan == _padChanStart) && _padGunExec) {
        _padFuncGetGunPos();
        _padFuncSetGunPort();
    }
    if (s_PadSendTaps) {
        _padFuncSendAuto(&p->tap_info[0]);
        _padFuncSendAuto(&p->tap_info[1]);
    }
    if (p->cmd_queued != 0) {
        return _padSioRW2(p, p->cmd_queued);
    }
    return _padSioRW2(p, PAD_CMD_READ);
}

static s32 PadStepId(PadInfo* p) {
    s32 ret;

    if (s_PadSendTaps) {
        _padFuncSendAuto(&p->tap_info[2]);
        _padFuncSendAuto(&p->tap_info[3]);
    }
    ret = _padSioRW2(p, p->cmd_queued ? 0 : _padModeMtap);
    if (ret >= 0) {
        s_PadBytesLeft = (ret & 0xF) * 2;
        if (s_PadBytesLeft == 0) {
            s_PadBytesLeft = 0x20;
        }
        ret = 0;
    }
    return ret;
}

// Step 3 of a controller transfer: sends the next byte. Returns the answer
// when it is 0x5A, 0 or a negative error, else -4.
//! @bug This is the first actuator byte, and PadStepData updates act_enable
//! only after it, so it goes by the transfer before: the actuator the game puts
//! there starts one vertical blank late every time.
static s32 PadStepCheck(PadInfo* p) {
    s32 mtap = 0;
    s32 ret;

    if ((p->recv_buf[0] >> 4) == PAD_ID_MTAP) {
        mtap = p->cmd_queued == 0;
    }
    ret = _padSioRW2(p, _padFuncGetTxd(p, mtap));
    if ((ret == 0x5A) || (ret == 0) || (ret < 0)) {
        return ret;
    }
    return -4;
}

// Step 4 of a controller transfer: exchanges the remaining payload bytes.
// Returns 0, -3 when an acknowledge times out, or a negative I/O error.
static s32 PadStepData(PadInfo* p) {
    s32 i;
    s32 ret;
    s32 mtap;
    s32 chan;
    s32 id;
    PadInfo* q;

    _padFuncCurrLimit(p);
    mtap = 0;
    if (_padModeMtap) {
        // The ID byte goes through an int, as in _padSioRW and _padSioRW2:
        // its high nibble is then taken with sra, as in the ROM.
        id = p->recv_buf[0];
        if ((id >> 4) == PAD_ID_MTAP) {
            mtap = p->cmd_queued == 0;
        }
    }
    if (mtap) {
        for (i = -1; i < 4; i++) {
            if (--s_PadBytesLeft <= 0) {
                break;
            }
            if (i >= 0) {
                _padFuncCurrLimit(&p->tap_info[i]);
            }
            ret = _padSioRW2(p, _padFuncGetTxd(p, 1));
            if (ret < 0) {
                return ret;
            }
            setRC2wait(60);
            if (!_padClrIntSio0()) {
                return -3;
            }
        }
    }
    q = NULL;
    chan = _padSioChan == 0;
    for (; s_PadBytesLeft > 1; s_PadBytesLeft--) {
        if (_padFixResult[chan] < 0) {
            break;
        }
        if (_padFixResult[chan] > 0) {
            q = _padInfoDir[chan].tap_info + _padFixResult[chan] - 1;
            _padFuncRecvAuto(q);
        }
        switch (_padFixResult[chan]) {
        case 4:
            _padFixResult[chan] = 3;
            break;
        case 3:
            _padFuncRecvAuto(q - 1);
            _padFixResult[chan] = 1;
            break;
        case 0:
        case 1:
            q = &_padInfoDir[chan];
            _padFuncRecvAuto(q);
            _padFuncClrCmdNo(q);
            _padFixResult[chan] = -1;
            break;
        }
        ret = _padSioRW(p, _padFuncGetTxd(p, mtap));
        if (ret < 0) {
            return ret;
        }
        setRC2wait(60);
        if (!_padClrIntSio0()) {
            return -3;
        }
    }
    while (--s_PadBytesLeft > 0) {
        ret = _padSioRW(p, _padFuncGetTxd(p, mtap));
        if (ret < 0) {
            return ret;
        }
        if (s_PadIfSio->baud != PAD_BAUD_FAST) {
            setRC2wait(60);
            if (!_padClrIntSio0()) {
                return -3;
            }
        }
    }
    _padWaitRXready();
    p->recv_buf[p->recv_len++] = s_PadIfSio->data;
    _padFuncNextPort(0);
    return 0;
}
