// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/include/psyq_private.h (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries. The PadState, InfoMode and InfoAct names
// are those of Sony's libpad.h, from the comments of that project's
// src/libpad_padentry_1.c and libpad_padentry_2.c.

#ifndef WILD9_PSYQ_LIBPAD_H
#define WILD9_PSYQ_LIBPAD_H

#include "types.h"

// PadGetState.
#define PadStateDiscon 0
#define PadStateFindPad 1
#define PadStateFindCTP1 2
#define PadStateFindCTP2 3
#define PadStateReqInfo 4
#define PadStateExecCmd 5
#define PadStateStable 6

// `term` of PadInfoMode.
#define InfoModeCurID 1
#define InfoModeCurExID 2
#define InfoModeCurExOffs 3
#define InfoModeIdTable 4

// `term` of PadInfoAct.
#define InfoActFunc 1
#define InfoActSub 2
#define InfoActSize 3
#define InfoActCurr 4
#define InfoActSign 5

// PadInfo.cur_id of a multitap.
#define PAD_ID_MTAP 8

// First reply byte of a controller in configuration mode.
#define PAD_REPLY_CONFIG 0xF3

// Controller commands. All but PAD_CMD_READ and PAD_CMD_CONFIG are for the
// configuration mode, which PAD_CMD_CONFIG enters and leaves.
#define PAD_CMD_READ 0x42
#define PAD_CMD_CONFIG 0x43
#define PAD_CMD_MODE 0x44
#define PAD_CMD_COUNTS 0x45
#define PAD_CMD_ACT 0x46
#define PAD_CMD_COMB 0x47
#define PAD_CMD_COMB_REST 0x4B
#define PAD_CMD_ID 0x4C
#define PAD_CMD_ACT_ALIGN 0x4D

// PadInfo.seq. The values between are the steps of a command sequence.
#define PAD_SEQ_NEW 0
#define PAD_SEQ_ENTER 1
#define PAD_SEQ_LEAVE 0xFE
#define PAD_SEQ_DONE 0xFF

// An entry of the kernel's interrupt queues (SysEnqIntRP, SysDeqIntRP): the
// kernel calls func1 and, when it returns non-zero, func2.
typedef struct {
    s32 next;           /* 0x00 */
    s32 (*func2)(void); /* 0x04 */
    s32 (*func1)(void); /* 0x08 */
    s32 unk_0c;         /* 0x0C */
} PadIntRP;

// Interrupt controller registers at 0x1F801070.
typedef struct {
    u32 stat; /* 0x00 I_STAT */
    u32 mask; /* 0x04 I_MASK */
} PadIntr;

// PadIntr.stat and mask.
#define PAD_INTR_VBLANK 0x1
#define PAD_INTR_SIO0 0x80

// SIO0 (controller and memory card port) registers at 0x1F801040.
typedef struct {
    u8 data;      /* 0x00 */
    u8 pad_01[3]; /* 0x01 */
    u16 stat;     /* 0x04 */
    u16 pad_06;   /* 0x06 */
    u16 mode;     /* 0x08 */
    u16 ctrl;     /* 0x0A */
    u16 pad_0c;   /* 0x0C */
    u16 baud;     /* 0x0E */
} PadSio;

// PadSio.stat. PAD_SIO_ACK is the level of the controller's acknowledge line.
#define PAD_SIO_TX_READY 0x1
#define PAD_SIO_RX_READY 0x2
#define PAD_SIO_ACK 0x80
#define PAD_SIO_IRQ 0x200

// PadSio.ctrl.
#define PAD_SIO_CTRL_SELECT 0x2
#define PAD_SIO_CTRL_CLEAR_IRQ 0x10
#define PAD_SIO_CTRL_RESET 0x40

// PadSio.baud. The rate is inverse to it.
#define PAD_BAUD 0x88
#define PAD_BAUD_FAST 0x22

// Root counter 2 registers. The counter ticks at the system clock, or at the
// system clock / 8 when RCNT2_MODE_CLOCK_DIV8 is set.
#define RCNT2_COUNT (*(volatile u16*)0x1F801120)
#define RCNT2_MODE (*(volatile u16*)0x1F801124)
#define RCNT2_TARGET (*(volatile u16*)0x1F801128)
#define RCNT2_MODE_CLOCK_DIV8 0x200

// One record of a controller's actuator table; the table's arithmetic uses
// its size of 5.
typedef struct {
    u8 func; /* 0x00 */
    u8 sub;  /* 0x01 */
    u8 size; /* 0x02 */
    u8 curr; /* 0x03 */
    u8 sign; /* 0x04 */
} PadActInfo;

// One record of a controller's combination table.
typedef struct {
    u8 num;       /* 0x00 */
    u8 pad_01[3]; /* 0x01 */
    u8* list;     /* 0x04 */
} PadCombInfo;

// libpad's record of one controller port.
typedef struct PadInfo {
    u16* id_table;                      /* 0x00 */
    PadActInfo* act_table;              /* 0x04 */
    PadCombInfo* comb_table;            /* 0x08 */
    struct PadInfo* tap_info;           /* 0x0C */
    struct PadInfo* head;               /* 0x10 */
    void (*send_func)(struct PadInfo*); /* 0x14 */
    s32 (*recv_func)(struct PadInfo*);  /* 0x18 */
    u8 pad_1c[4];                       /* 0x1C */
    u8* align_data;                     /* 0x20 */
    u8 cmd_param;                       /* 0x24 */
    u8 pad_25[3];                       /* 0x25 */
    u8* act_data;                       /* 0x28 */
    u8* cmd_data;                       /* 0x2C */
    u8* rx_buf;                         /* 0x30 */
    u8 act_len;                         /* 0x34 */
    u8 rx_len;                          /* 0x35 */
    u8 cmd_len;                         /* 0x36 */
    u8 cmd_queued;                      /* 0x37 */
    u8 cmd_taken;                       /* 0x38 */
    u8 unk_39;                          /* 0x39 */
    u8 pad_3a[2];                       /* 0x3A */
    u8* recv_buf;                       /* 0x3C */
    u8* send_buf;                       /* 0x40 */
    u8 recv_len;                        /* 0x44 */
    u8 send_len;                        /* 0x45 */
    u8 seq;                             /* 0x46 */
    u8 index;                           /* 0x47 */
    u8 count;                           /* 0x48 */
    u8 state;                           /* 0x49 */
    u8 retry;                           /* 0x4A */
    u8 pad_4b;                          /* 0x4B */
    s32 fail_count;                     /* 0x4C */
    u8 unk_50;                          /* 0x50 */
    u8 mode_offs;                       /* 0x51 */
    u8 mode_lock;                       /* 0x52 */
    u8 mode_same;                       /* 0x53 */
    u8 pad_54[3];                       /* 0x54 */
    u8 act_enable[6];                   /* 0x57 */
    u8 act_align[6];                    /* 0x5D */
    u8 info_buf[0x80];                  /* 0x63 */
    u8 id_num;                          /* 0xE3 */
    u8 cur_ex_offs;                     /* 0xE4 */
    u8 pad_e5;                          /* 0xE5 */
    u16 cur_ex_id;                      /* 0xE6 */
    u8 cur_id;                          /* 0xE8 */
    u8 act_num;                         /* 0xE9 */
    u8 comb_num;                        /* 0xEA */
    u8 unk_eb;                          /* 0xEB */
    u16 comb_size;                      /* 0xEC */
    u16 prev_reply;                     /* 0xEE */
} PadInfo;

#endif
