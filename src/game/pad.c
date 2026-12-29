// SPDX-License-Identifier: AGPL-3.0-or-later
// The pad module (PadReplaySetBuffer to PadRead).

#include "types.h"
#include "decomp.h"
#include "functions.h"
#include "globals.h"
#include "frame.h"

// Button maps from the raw pad bits to the game's (PadMapButtons): the default
// one and the two that vars.buttonMap selects for pad 0.
static u16 s_ButtonMapDefault[16] = {
    0x1000, 0x4000, 0x8000, 0x2000, 0x0010, 0x0080, 0x0020, 0x0040,
    0x0004, 0x0001, 0x0008, 0x0002, 0x0800, 0x0100, 0x0200, 0x0400,
};
static u16 s_ButtonMap1[16] = {
    0x1000, 0x4000, 0x8000, 0x2000, 0x0008, 0x0004, 0x0020, 0x0010,
    0x0080, 0x0001, 0x0040, 0x0002, 0x0800, 0x0100, 0x0200, 0x0400,
};
static u16 s_ButtonMap2[16] = {
    0x1000, 0x4000, 0x8000, 0x2000, 0x0020, 0x0010, 0x0040, 0x0080,
    0x0004, 0x0001, 0x0008, 0x0002, 0x0800, 0x0100, 0x0200, 0x0400,
};

// The actuator alignment PadRead passes to PadSetActAlign, and the replay
// mode (PAD_REPLAY_*), which other modules reach through lui/%lo, not $gp.
static u8 s_PadActAlign[6] = {0, 1, 0xFF, 0xFF, 0xFF, 0xFF};
s32 g_PadReplayMode = PAD_REPLAY_OFF;

// Per port tables. They lie in .sbss before the commons, among the `.lcomm`
// statics of each module, and PadInit reaches their second elements
// through $gp, which ASPSX does only for a symbol its module defines.
static u8 s_PadActReady[2];
static s32 s_PadTypes[2];
static u8 s_PadActData[2][2];
static s32 s_SmallMotorPhase[2];
static s32 s_SmallMotorLevel[2];

// Tentative definitions: commons in the ROM, reached through $gp here.
PadReplayEntry* g_PadReplay;
s32 g_PadReplayIndex;
s32 g_PadReplayStartFrame;
u16* g_ButtonMap;

// The bodies of PadSetSmallMotor and PadSetBigMotor, which PadSetMotors has
// inlined although it comes first. The u8 parameter is the `andi 0xFF`
// PadSetMotors applies to its s32 arguments.
static inline void PadSetSmallMotorInline(s32 port, u8 value) {
    if ((g_ScriptGlobals.vars.vibrationOn != 0 &&
         g_PadReplayMode != PAD_REPLAY_PLAYING) ||
        value == 0) {
        s_SmallMotorLevel[port] = value;
    }
}

static inline void PadSetBigMotorInline(s32 port, u8 value) {
    if ((g_ScriptGlobals.vars.vibrationOn != 0 &&
         g_PadReplayMode != PAD_REPLAY_PLAYING) ||
        value == 0) {
        s_PadActData[port][1] = value;
    }
}

void PadReplaySetBuffer(PadReplayEntry* buffer) {
    g_PadReplay = buffer;
    if (buffer != NULL) {
        g_PadReplayMode = PAD_REPLAY_PLAY;
    } else {
        g_PadReplayMode = PAD_REPLAY_OFF;
    }
}

void PadReplayStart(void) {
    if (g_PadReplay != 0) {
        g_PadReplayIndex = 0;
        g_PadReplayMode |= PAD_REPLAY_RUNNING;
        g_PadReplayStartFrame = g_LogicFrameCount;
    }
}

void PadReplayStop(void) { g_PadReplayMode = PAD_REPLAY_OFF; }

void PadSetMotors(s32 arg0, s32 arg1, s32 arg2) {
    PadSetSmallMotorInline(arg0, arg1);
    PadSetBigMotorInline(arg0, arg2);
}

void PadSetSmallMotor(s32 arg0, u8 arg1) { PadSetSmallMotorInline(arg0, arg1); }

void PadSetBigMotor(s32 arg0, u8 arg1) { PadSetBigMotorInline(arg0, arg1); }

void PadRumblesClear(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        g_PadRumbles[i].smallLevel = 0;
        g_PadRumbles[i].smallFrames = 0;
        g_PadRumbles[i].bigLevel = 0;
        g_PadRumbles[i].bigFrames = 0;
    }
}

void PadRumbleSmall(s32 index, s32 arg1, s32 value) {
    PadRumble* entry;

    if (index < 2) {
        entry = &g_PadRumbles[index];
        if (value >= entry->smallLevel) {
            entry->smallLevel = value;
            entry->smallFrames = arg1;
        }
    }
}

void PadRumbleBig(s32 index, s32 arg1, s32 value) {
    PadRumble* entry;

    if (index < 2) {
        entry = &g_PadRumbles[index];
        if (value >= entry->bigLevel) {
            entry->bigLevel = value;
            entry->bigFrames = arg1;
        }
    }
}

void PadRumblesTick(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        if (g_PadRumbles[i].smallFrames != 0) {
            if (--g_PadRumbles[i].smallFrames > 0) {
                PadSetSmallMotor(i, g_PadRumbles[i].smallLevel);
            } else {
                PadSetSmallMotor(i, 0);
                g_PadRumbles[i].smallLevel = 0;
            }
        }
        if (g_PadRumbles[i].bigFrames != 0) {
            if (--g_PadRumbles[i].bigFrames > 0) {
                PadSetBigMotor(i, g_PadRumbles[i].bigLevel);
            } else {
                PadSetBigMotor(i, 0);
                g_PadRumbles[i].bigLevel = 0;
            }
        }
    }
}

s32 PadMapButtons(u16* flags, u16 mask) {
    s32 result;

    result = (flags[0] & mask) != 0;
    if (flags[1] & mask) {
        result |= BUTTON_DOWN;
    }
    if (flags[2] & mask) {
        result |= BUTTON_LEFT;
    }
    if (flags[3] & mask) {
        result |= BUTTON_RIGHT;
    }
    if (flags[7] & mask) {
        result |= BUTTON_CROSS;
    }
    if (flags[6] & mask) {
        result |= BUTTON_CIRCLE;
    }
    if (flags[4] & mask) {
        result |= BUTTON_TRIANGLE;
    }
    if (flags[5] & mask) {
        result |= BUTTON_SQUARE;
    }
    if (flags[9] & mask) {
        result |= BUTTON_L2;
    }
    if (flags[11] & mask) {
        result |= BUTTON_R2;
    }
    if (flags[8] & mask) {
        result |= BUTTON_L1;
    }
    if (mask & flags[10]) {
        result |= BUTTON_R1;
    }
    if (mask & flags[13]) {
        result |= BUTTON_SELECT;
    }
    if (mask & flags[12]) {
        result |= BUTTON_START;
    }
    if (mask & flags[14]) {
        result |= BUTTON_L3;
    }
    if (mask & flags[15]) {
        result |= BUTTON_R3;
    }
    return result;
}

// Updates a pad state from its raw buttons: the low half holds the buttons
// held, the high half those pressed this frame. Pad 0 is recorded to or
// replayed from g_PadReplay, by g_PadReplayMode.
void PadStateUpdate(PadInput* pad, u16 raw) {
    s32 buttons;
    s32 frame;
    s32 old;

    if (pad == g_Pads && g_PadReplayMode == PAD_REPLAY_PLAYING) {
        if (g_LogicFrameCount - g_PadReplayStartFrame >=
            g_PadReplay[g_PadReplayIndex].endFrame) {
            if (++g_PadReplayIndex >= 10000) {
                g_PadReplayIndex = 9999;
            }
        }
        buttons = PadMapButtons(
            s_ButtonMapDefault, g_PadReplay[g_PadReplayIndex].buttons);
    } else if (pad == g_Pads && g_PadReplayMode == PAD_REPLAY_RECORDING) {
        g_PadReplay[g_PadReplayIndex].endFrame = frame =
            g_LogicFrameCount - g_PadReplayStartFrame;
        if (raw != g_PadReplay[g_PadReplayIndex].buttons) {
            if (++g_PadReplayIndex >= 10000) {
                g_PadReplayIndex = 9999;
            }
            g_PadReplay[g_PadReplayIndex].endFrame = frame;
            g_PadReplay[g_PadReplayIndex].buttons = raw;
        }
        buttons = PadMapButtons(s_ButtonMapDefault, raw);
    } else {
        buttons = PadMapButtons(g_ButtonMap, raw);
    }
    old = pad->buttons;
    pad->buttons = buttons | (((old ^ buttons) & buttons) << 16);
    buttons = PadMapButtons(s_ButtonMapDefault, raw);
    old = pad->defaultButtons;
    pad->defaultButtons = buttons | (((old ^ buttons) & buttons) << 16);
}

void PadInit(s32 arg0) {
    if (arg0 == 0) {
        PadInitDirect((u8*)&g_PadBuffers[0], (u8*)&g_PadBuffers[1]);
        PadStartCom();
        s_PadTypes[0] = g_PadBuffers[0].type;
        s_PadTypes[1] = g_PadBuffers[1].type;
    }
    s_PadActReady[0] = 0;
    s_PadActReady[1] = 0;
    s_PadActData[0][0] = 0;
    s_PadActData[0][1] = 0;
    s_PadActData[1][0] = 0;
    s_PadActData[1][1] = 0;
    s_SmallMotorPhase[0] = 0;
    s_SmallMotorPhase[1] = 0;
    s_SmallMotorLevel[0] = 0;
    s_SmallMotorLevel[1] = 0;
}

void PadSticksFromButtons(PadInput* pad) {
    s32 buttons = pad->buttons;

    if (buttons & BUTTON_LEFT) {
        pad->leftX = -0x80;
    } else if (buttons & BUTTON_RIGHT) {
        pad->leftX = 0x80;
    } else {
        pad->leftX = 0;
    }
    buttons = pad->buttons;

    if (buttons & BUTTON_UP) {
        pad->leftY = -0x80;
    } else if (buttons & BUTTON_DOWN) {
        pad->leftY = 0x80;
    } else {
        pad->leftY = 0;
    }
    pad->rightX = 0;
    pad->rightY = 0;
}

s32 PadStickCenter(s32 value, s32 range) {
    s32 inside;

    value -= 0x80;
    if (range == 0x80) {
        inside = (u32)(value + 0x22) < 0x45;
    } else {
        inside = (u32)(value + 0x20) < 0x41;
    }
    if (inside) {
        value = 0;
    }
    return value;
}

void PadRead(s32 port) {
    PadBuffer* buf = &g_PadBuffers[port];
    PadInput* pad = &g_Pads[port];
    s32 state = PadGetState(port << 4);
    s32 buttons;

    if (port == 0) {
        if (state == PadStateStable) {
            g_ScriptGlobals.vars.padPresentTimer = 10;
        } else if (g_ScriptGlobals.vars.padPresentTimer > 0) {
            g_ScriptGlobals.vars.padPresentTimer--;
        }
    }
    if (state == PadStateFindPad || s_PadTypes[port] != buf->type) {
        s_PadActReady[port] = 0;
    }
    s_PadTypes[port] = buf->type;
    if (s_PadActReady[port] == 0) {
        PadSetAct(port << 4, s_PadActData[port], 2);
        if (state == PadStateFindCTP1) {
            s_PadActReady[port] = 1;
        } else if (state == PadStateStable &&
                   PadSetActAlign(port << 4, s_PadActAlign) != 0) {
            s_PadActReady[port] = 1;
        }
    }
    s_SmallMotorPhase[port] += s_SmallMotorLevel[port];
    if (s_SmallMotorPhase[port] >= 0xFF) {
        s_PadActData[port][0] = 1;
        s_SmallMotorPhase[port] -= 0xFF;
    } else {
        s_PadActData[port][0] = 0;
    }
    if (buf->status == 0) {
        g_ButtonMap = s_ButtonMapDefault;
        if (port == 0 &&
            !(g_ScriptGlobals.vars.levelFlags & LEVEL_FLAG_DEFAULT_BUTTONS)) {
            switch (g_ScriptGlobals.vars.buttonMap) {
            case 1:
                g_ButtonMap = s_ButtonMap1;
                break;
            case 2:
                g_ButtonMap = s_ButtonMap2;
                break;
            }
        }
        switch (buf->type) {
        case PAD_TYPE_DIGITAL:
            if (port == 0) {
                g_ScriptGlobals.vars.padStatus = PAD_STATUS_DIGITAL;
            }
            buttons =
                (((buf->buttons & 0xFF) << 8) | (buf->buttons >> 8)) ^ 0xFFFF;
            PadStateUpdate(pad, buttons);
            PadSticksFromButtons(pad);
            break;
        case PAD_TYPE_ANALOG:
            if (port == 0) {
                g_ScriptGlobals.vars.padStatus = PAD_STATUS_ANALOG;
            }
            pad->rightX = PadStickCenter(buf->rightX, pad->rightX);
            pad->rightY = PadStickCenter(buf->rightY, pad->rightY);
            pad->leftX = PadStickCenter(buf->leftX, pad->leftX);
            pad->leftY = PadStickCenter(buf->leftY, pad->leftY);
            buttons = ((((buf->buttons & 0xFF) << 8) | (buf->buttons >> 8)) ^
                       0xFFFF) &
                      0xFFF;
            if (pad->leftX < 0) {
                buttons |= 0x8000;
            } else if (pad->leftX > 0) {
                buttons |= 0x2000;
            }
            if (pad->leftY < 0) {
                buttons |= 0x1000;
            } else if (pad->leftY > 0) {
                buttons |= 0x4000;
            }
            PadStateUpdate(pad, buttons);
            if (g_PadReplayMode == PAD_REPLAY_PLAYING) {
                PadSticksFromButtons(pad);
            }
            break;
        default:
            if (port == 0) {
                g_ScriptGlobals.vars.padStatus = PAD_STATUS_UNSUPPORTED;
            }
            break;
        }
    } else if (buf->status == 0xFF && port == 0) {
        g_ScriptGlobals.vars.padStatus = PAD_STATUS_MISSING;
    }
}
