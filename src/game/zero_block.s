/* SPDX-License-Identifier: AGPL-3.0-or-later */
/*
 * 4 KB of zeros between Atan2 (camera) and func_800239D8, the only gap in the
 * game's code. Nothing refers to them and what they were is not known.
 */

.include "macro.inc"

.section .text, "ax"

dlabel D_800229D8
    .space 0x1000
enddlabel D_800229D8
