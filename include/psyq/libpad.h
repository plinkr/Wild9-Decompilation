// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/include/psyq_private.h (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#ifndef WILD9_PSYQ_LIBPAD_H
#define WILD9_PSYQ_LIBPAD_H

#include "types.h"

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
