/* SPDX-License-Identifier: AGPL-3.0-or-later */
/*
 * The PS-X EXE header. The linker script defines __text_size, the loaded image
 * without the header (scripts/link_units.py).
 */

.section .data

    .ascii "PS-X EXE"
    .word 0, 0
    .word entrypoint    /* initial PC */
    .word 0             /* initial $gp, which entrypoint sets */
    .word __text_start  /* load address */
    .word __text_size
    .word 0, 0          /* .data */
    .word 0, 0          /* .bss */
    .word 0x801FFFF0    /* initial $sp */
    .word 0
    .word 0, 0, 0, 0, 0
    .ascii "Sony Computer Entertainment Inc. for North America area"
    .balign 0x800, 0
