// SPDX-License-Identifier: AGPL-3.0-or-later
// LIBPAD PADMAIN.OBJ.
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libpad_padmain.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.
// The names of the external data are PsyQ 4.5's, from the same project's
// docs/spec/code/subsystems/psyq/libpad.md; _padIsVsync and _padIntPad
// are 4.6's. PadTransferStep has no name in any release: this one is this
// project's.

#include "types.h"
#include "functions.h"
#include "globals.h"

static s32 _padIsVsync(void);
static s32 _padIntPad(void);
static void PadTransferStep(PadInfo* p);

// The version record of the library ("Ps", library 0x0C), which nothing reads.
// It says 0x1043 where the other libraries of the game say 0x0042.
static s32 D_80076424[2] = {0x280C7350, 0x1043062C};

// What PadInitDirect and _padInitDirSeq install. Nothing in the game installs
// the three light gun hooks.
void (*_padFuncNextPort)(s32) = NULL;
void (*_padFuncClrInfo)(PadInfo*) = NULL;
u8 (*_padFuncGetTxd)(PadInfo*, s32) = NULL;
void (*_padFuncCurrLimit)(PadInfo*) = NULL;
s32 (*_padFuncPtr2Port)(PadInfo*) = NULL;
PadInfo* (*_padFuncPort2Info)(s32) = NULL;
s32 (*_padFuncSendAuto)(PadInfo*) = NULL;
s32 (*_padFuncChkEng)(PadInfo*) = NULL;
void (*_padFuncRecvAuto)(PadInfo*) = NULL;
void (*_padFuncClrCmdNo)(PadInfo*) = NULL;
void (*_padFuncIntGun)(void) = NULL;
void (*_padFuncSetGunPort)(void) = NULL;
void (*_padFuncGetGunPos)(void) = NULL;

PadInfo* _padInfoDir = NULL;
// The interrupt handler serves the ports only while this is set.
s32 _padIntExec = 0;
s32 _padGunExec = 0;
// The port being served and the step of its transfer.
s32 _padSioChan = 0;
s32 _padSioState = 0;
s32 _padTotalCurr = 0;
s32 _padModeMtap = 0;
// The first and the last port served.
s32 _padChanStart = 0;
s32 _padChanStop = 1;
// Per port, 0 while a reply waits for _padFuncRecvAuto and -1 when none does.
// Positive only with a multitap, which nothing in the game sets.
s32 _padFixResult[2] = {-1, -1};

static volatile PadIntr* s_PadIntr = (volatile PadIntr*)0x1F801070;
static volatile PadSio* s_PadSio = (volatile PadSio*)0x1F801040;
static s32 s_PadVsync = 0;

// The entry the object puts in the kernel's interrupt queue 2.
static PadIntRP s_PadIntEntry;
// Per port, the vertical blanks it has been switched off, up to 150.
static s32 s_PadOffTime[2];

u32 PadEnableCom(u32 mode) {
    u32 old = (_padChanStop << 1) | (_padChanStart == 0);

    if (old == mode) {
        return old;
    }
    _padIntExec = 0;
    if (mode & 1) {
        _padChanStart = 0;
        if (s_PadOffTime[0] >= 150) {
            _padFuncClrInfo(&_padInfoDir[0]);
        }
        s_PadOffTime[0] = 0;
    } else {
        _padChanStart = 1;
    }
    if (mode & 2) {
        _padChanStop = 1;
        if (s_PadOffTime[1] >= 150) {
            _padFuncClrInfo(&_padInfoDir[1]);
        }
        s_PadOffTime[1] = 0;
    } else {
        _padChanStop = 0;
    }
    _padIntExec = 1;
    return old;
}

// Fills the kernel interrupt queue entry used by _padStartCom.
void _padSetVsyncParam(void) {
    s_PadIntEntry.func2 = _padIntPad;
    s_PadIntEntry.func1 = _padIsVsync;
    s_PadIntEntry.next = 0;
    s_PadIntEntry.unk_0c = 0;
}

static s32 _padIsVsync(void) {
    if (!(s_PadIntr->mask & PAD_INTR_VBLANK) ||
        !(s_PadIntr->stat & PAD_INTR_VBLANK)) {
        return 0;
    }
    if (_padFuncIntGun != NULL) {
        _padFuncIntGun();
    }
    return 1;
}

static s32 _padIntPad(void) {
    if (s_PadSio->ctrl & PAD_SIO_CTRL_SELECT) {
        s_PadSio->ctrl = 0;
        return 0;
    }
    s_PadVsync = 1;
    if ((_padChanStart != 0) && (s_PadOffTime[0] < 150)) {
        s_PadOffTime[0]++;
    }
    if ((_padChanStop == 0) && (s_PadOffTime[1] < 150)) {
        s_PadOffTime[1]++;
    }
    if (_padIntExec && (_padChanStart <= _padChanStop)) {
        _padSioState = 0;
        _padSioChan = _padChanStart;
        if (!_padInitSioMode(&_padInfoDir[_padSioChan])) {
            _padFuncNextPort(0xFFFF);
        }
        _padTotalCurr = 0;
        while (_padSioChan <= _padChanStop) {
            PadTransferStep(&_padInfoDir[_padSioChan]);
        }
        s_PadSio->baud = PAD_BAUD;
    }
    return 0;
}

// Returns and clears the flag the interrupt handler sets at each vertical blank
// that finds the port idle.
s32 _padChkVsync(void) {
    s32 ret = s_PadVsync;

    s_PadVsync = 0;
    return ret;
}

void _padStartCom(void) {
    _padIntExec = 0;
    EnterCriticalSection();
    SysDeqIntRP(2, &s_PadIntEntry);
    SysEnqIntRP(2, &s_PadIntEntry);
    s_PadIntr->stat = ~PAD_INTR_VBLANK;
    s_PadIntr->mask |= PAD_INTR_VBLANK;
    ChangeClearRCnt(3, 0);
    ExitCriticalSection();
    _padFuncClrInfo(&_padInfoDir[0]);
    _padFuncClrInfo(&_padInfoDir[1]);
    s_PadOffTime[0] = s_PadOffTime[1] = 0;
    _padIntExec = 1;
}

void _padStopCom(void) {
    EnterCriticalSection();
    ChangeClearRCnt(3, 1);
    SysDeqIntRP(2, &s_PadIntEntry);
    ExitCriticalSection();
}

s32 _padInitSioMode(PadInfo* p) {
    s_PadSio->ctrl = PAD_SIO_CTRL_RESET;
    s_PadSio->ctrl = 0;
    s_PadSio->mode = 0xD;
    s_PadSio->baud = PAD_BAUD;
    setRC2wait(p->cur_id == PAD_ID_MTAP ? 80 : 145);
    s_PadSio->ctrl = _padSioChan != 0 ? 0x3003 : 0x1003;
    if (_padFixResult[_padSioChan] >= 0) {
        while (_padFixResult[_padSioChan] > 0) {
            _padFixResult[_padSioChan]--;
            _padFuncRecvAuto(&p->tap_info[_padFixResult[_padSioChan]]);
        }
        if (_padFixResult[_padSioChan] == 0) {
            _padFixResult[_padSioChan] = -1;
            _padFuncRecvAuto(p);
            _padFuncClrCmdNo(p);
        }
    }
    if (s_PadSio->stat & PAD_SIO_IRQ) {
        s_PadSio->ctrl |= PAD_SIO_CTRL_CLEAR_IRQ;
        if (s_PadSio->stat & PAD_SIO_IRQ) {
            while (!chkRC2wait()) {
            }
            s_PadSio->data = 1;
            // PsyQ 4.4 waits 2000 here; this libpad release waits 100.
            setRC2wait(100);
            if (!_padClrIntSio0()) {
                return 0;
            }
            _padWaitRXready();
            s_PadSio->data;
            setRC2wait(430);
            while (!(s_PadIntr->stat & PAD_INTR_SIO0)) {
                if (chkRC2wait()) {
                    return 0;
                }
            }
            s_PadSio->data = PAD_CMD_READ;
            setRC2wait(60);
            if (!_padClrIntSio0()) {
                return 0;
            }
            _padWaitRXready();
            s_PadSio->data;
            setRC2wait(430);
            while (!(s_PadIntr->stat & PAD_INTR_SIO0)) {
                if (chkRC2wait()) {
                    return 0;
                }
            }
            s_PadSio->data = 1;
            setRC2wait(60);
            if (!_padClrIntSio0()) {
                return 0;
            }
            _padWaitRXready();
            s_PadSio->data;
            return 0;
        }
        s_PadIntr->stat = ~PAD_INTR_SIO0;
    }
    if ((p->unk_50 != 0) && (p->cmd_queued != 0)) {
        return 0;
    }
    return 1;
}

static void PadTransferStep(PadInfo* p) {
    s32 ret = padIntFunc[_padSioState++](p);

    if (ret >= 0) {
        if ((_padSioState != 0) &&
            ((_padSioState != 3) || (*p->recv_buf != 0x80))) {
            setRC2wait(60);
            if (!_padClrIntSio0()) {
                _padFuncNextPort(-3);
            }
        }
        if (_padSioState >= 5) {
            _padSioState--;
        }
    } else {
        _padFuncNextPort(ret);
    }
}

// Exchanges one byte with the controller on the port being served.
s32 _padSioRW(PadInfo* p, s32 data) {
    s32 baud;
    s32 ret;
    s32 id;

    if (data < 0) {
        ret = s_PadSio->data;
        p->recv_len = 0xFF;
        p->send_len = 1;
        *p->send_buf = ~data;
        while (!(s_PadSio->stat & PAD_SIO_TX_READY)) {
        }
        while (!chkRC2wait()) {
        }
        s_PadSio->data = ~data;
    } else {
        id = *p->recv_buf;
        baud = PAD_BAUD;
        if (((id >> 4) == PAD_ID_MTAP) && (p->recv_len >= 9)) {
            baud = PAD_BAUD_FAST;
        }
        // setRC2wait, written out: the original has no call here.
        _waitTime = 430;
        _startTime = RCNT2_COUNT;
        while (!(s_PadSio->stat & PAD_SIO_RX_READY)) {
        }
        ret = s_PadSio->data;
        s_PadSio->baud = baud;
        while (!(s_PadIntr->stat & PAD_INTR_SIO0)) {
            if (chkRC2wait()) {
                return -20;
            }
        }
        s_PadSio->data = data;
        if (baud == PAD_BAUD_FAST) {
            s_PadIntr->stat = ~PAD_INTR_SIO0;
            s_PadSio->ctrl |= PAD_SIO_CTRL_CLEAR_IRQ;
        }
        p->send_len++;
        p->recv_buf[p->recv_len] = ret;
        p->recv_len++;
    }
    return ret;
}

// Exchanges one byte with the controller; -2 when the interrupt is late.
s32 _padSioRW2(PadInfo* p, s32 data) {
    s32 baud;
    s32 ret;
    s32 id = *p->recv_buf;
    u32 now;

    baud = PAD_BAUD;
    if (((id >> 4) == PAD_ID_MTAP) && (p->recv_len >= 9)) {
        baud = PAD_BAUD_FAST;
    }
    // A `while` loop here does not match.
    do {
    } while (!(s_PadSio->stat & PAD_SIO_RX_READY));
    setRC2wait(400);
    ret = s_PadSio->data;
    if ((p->recv_len != 0) || ((ret >> 4) != PAD_ID_MTAP)) {
        s_PadSio->baud = baud;
    } else {
        s_PadSio->baud = PAD_BAUD_FAST;
    }
    while (!(s_PadIntr->stat & PAD_INTR_SIO0)) {
        now = RCNT2_COUNT;
        if (now < _startTime) {
            if (RCNT2_TARGET != 0) {
                now += RCNT2_TARGET;
            } else {
                now += 0x10000;
            }
        }
        if (RCNT2_MODE & RCNT2_MODE_CLOCK_DIV8) {
            if (now - _startTime >= _waitTime) {
                return -2;
            }
        } else {
            if ((now - _startTime) / 8 >= _waitTime) {
                return -2;
            }
        }
    }
    if ((p->cur_id != PAD_ID_MTAP) && (_padSioState == 2)) {
        setRC2wait(60);
        while (!chkRC2wait()) {
        }
    }
    s_PadSio->data = data;
    if ((_padSioState == 3) && (ret == 0x80)) {
        s_PadIntr->stat = ~PAD_INTR_SIO0;
        s_PadSio->ctrl |= PAD_SIO_CTRL_CLEAR_IRQ;
    }
    p->send_len++;
    if (p->recv_len != 0xFF) {
        p->recv_buf[p->recv_len] = ret;
    }
    p->recv_len++;
    return ret;
}

s32 _padClrIntSio0(void) {
    s_PadIntr->stat = ~PAD_INTR_SIO0;
    while (s_PadSio->stat & PAD_SIO_ACK) {
        if (chkRC2wait()) {
            return 0;
        }
    }
    s_PadSio->ctrl |= PAD_SIO_CTRL_CLEAR_IRQ;
    return 1;
}

void _padWaitRXready(void) {
    while (!(s_PadSio->stat & PAD_SIO_RX_READY)) {
    }
}
