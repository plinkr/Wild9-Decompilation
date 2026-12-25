// SPDX-License-Identifier: AGPL-3.0-or-later

// The heap module (src/game/heap.c): the game's allocator over the memory
// from the end of the bss to 0x801FF000, its deferred free per draw buffer, the
// ordering tables' allocation and the screen setup.

#ifndef WILD9_HEAP_H
#define WILD9_HEAP_H

#include "types.h"

// The header in front of every block. All blocks are linked in address order
// through `prev` and `next`; a free block is also on the free list and a used
// one on the used list (or a deferred list), through `listNext` and
// `listPrev`. `size` is the data size of a used block and minus the data size
// of a free one.
typedef struct HeapBlock {
    struct HeapBlock* prev;     /* 0x00 */
    struct HeapBlock* next;     /* 0x04 */
    struct HeapBlock* listNext; /* 0x08 */
    struct HeapBlock* listPrev; /* 0x0C */
    s32 size;                   /* 0x10 */
} HeapBlock;

// The free list, in address order, and the used list, newest first.
typedef struct {
    HeapBlock* freeHead; /* 0x00 */
    HeapBlock* freeTail; /* 0x04 */
    HeapBlock* used;     /* 0x08 */
} HeapLists;

// The first block: LIBSN's start-up code stores the end of the bss here.
extern HeapBlock* g_HeapBase;

s32 HeapBlockCheck(HeapBlock* block, s32 checkLists);
s32 HeapPtrCheck(void* ptr);
void HeapBlockMerge(HeapBlock* block);
void HeapFreeListInsert(HeapBlock* block);
void HeapReset(void);
void* HeapShrinkFront(void* ptr, void* start);
void* HeapShrink(void* ptr, s32 size);
void* HeapAlloc(s32 size);
void* HeapAllocTop(s32 size);
s32 HeapFree(void* ptr);
void HeapFlushDeferred(void);
s32 HeapFreeDeferred(void* ptr);
u32 HeapFreeBytes(void);
s32 HeapLargestFree(void);
void HeapWalk(void);
s32 HeapTotalBytes(void);
s32 HeapAllocCount(void);
void OrderingTablesAlloc(void);
void ScreenInit(u16 width, u16 height, s32 unused);

#endif
