// SPDX-License-Identifier: AGPL-3.0-or-later
// The heap module (HeapBlockCheck to ScreenInit): the game's allocator, a
// first fit over the memory from the end of the bss (g_HeapBase) to HEAP_END,
// with a deferred free per draw buffer for the GPU packets; then the ordering
// tables' allocation and the screen setup, which LevelLoad and
// LevelLoadingScreen call after HeapReset.

#include "types.h"
#include "decomp.h"
#include "functions.h"
#include "globals.h"
#include "camera.h"
#include "frame.h"
#include "gte.h"
#include "heap.h"
#include "vram.h"

#define HEAP_END 0x801FF000

// Live allocations, printed by DebugOverlayDraw, and blocks in the address
// chain, free or used.
static s32 s_HeapAllocCount = 0;
static s32 s_HeapBlockCount = 0;
// Not used here: every module reaches it as another's. Its place, before
// frame's data, says heap or frame; heap is a choice.
s32 g_ErrorCount = 0;

// Tentative definitions: commons in the ROM. g_HeapDeferred holds a list per
// draw buffer of the blocks HeapFreeDeferred took off the used list.
HeapBlock* g_HeapDeferred[2];
HeapLists g_HeapLists;

// Checks that block is in the heap and that its links agree with its
// neighbours'; returns 0 or a negative error code.
s32 HeapBlockCheck(HeapBlock* block, s32 checkLists) {
    HeapBlock* cur;

    for (cur = g_HeapBase; cur != NULL; cur = cur->next) {
        if (block == cur) {
            if ((cur->next != NULL) && (cur->next->prev != cur)) {
                return -1;
            }
            if ((block->prev != NULL) && (block->prev->next != block)) {
                return -2;
            }
            if (checkLists) {
                if ((block->listNext != NULL) &&
                    (block->listNext->listPrev != block)) {
                    return -3;
                }
                if ((block->listPrev != NULL) &&
                    (block->listPrev->listNext != block)) {
                    return -4;
                }
            }
            return 0;
        }
    }
    return -5;
}

// HeapBlockCheck on the block of an allocation, which must also be used.
s32 HeapPtrCheck(void* ptr) {
    HeapBlock* block = (HeapBlock*)ptr - 1;
    s32 ret = HeapBlockCheck(block, 1);

    if ((ret == 0) && (block->size < 0)) {
        ret = -6;
    }
    return ret;
}

// Merges a free block with the free blocks right after and right before it.
void HeapBlockMerge(HeapBlock* block) {
    HeapBlock* other;
    HeapBlock* next;
    HeapBlock* link;

    other = block->listNext;
    if ((other != NULL) && (other == block->next)) {
        block->size += other->size - (s32)sizeof(HeapBlock);
        s_HeapBlockCount--;
        next = other->next;
        block->next = next;
        if (next != NULL) {
            next->prev = block;
        }
        link = other->listNext;
        block->listNext = link;
        if (link != NULL) {
            link->listPrev = block;
        } else {
            g_HeapLists.freeTail = block;
        }
    }
    other = block->listPrev;
    if ((other != NULL) && (other == block->prev)) {
        other->size += block->size - (s32)sizeof(HeapBlock);
        s_HeapBlockCount--;
        next = block->next;
        other->next = next;
        if (next != NULL) {
            next->prev = other;
        }
        link = block->listNext;
        other->listNext = link;
        if (link != NULL) {
            link->listPrev = other;
        } else {
            g_HeapLists.freeTail = other;
        }
    }
}

// Links a block just freed into the free list after the nearest free block
// before it in memory, which keeps the list in address order.
void HeapFreeListInsert(HeapBlock* block) {
    HeapBlock* prev = block->prev;
    HeapBlock* next;

    while (1) {
        if (prev == NULL) {
            block->listPrev = NULL;
            next = g_HeapLists.freeHead;
            block->listNext = next;
            if (next != NULL) {
                next->listPrev = block;
            } else {
                g_HeapLists.freeTail = block;
            }
            g_HeapLists.freeHead = block;
            return;
        }
        if (prev->size < 0) {
            block->listPrev = prev;
            next = prev->listNext;
            block->listNext = next;
            if (next != NULL) {
                next->listPrev = block;
            } else {
                g_HeapLists.freeTail = block;
            }
            prev->listNext = block;
            return;
        }
        prev = prev->prev;
    }
}

void HeapReset(void) {
    g_HeapLists.freeHead = g_HeapBase;
    g_HeapBase->next = NULL;
    g_HeapLists.freeHead->prev = NULL;
    g_HeapLists.freeHead->listNext = NULL;
    g_HeapLists.freeHead->listPrev = NULL;
    g_HeapLists.freeHead->size =
        -(HEAP_END - (s32)g_HeapBase - (s32)sizeof(HeapBlock));
    g_HeapLists.used = NULL;
    s_HeapAllocCount = 0;
    s_HeapBlockCount = 1;
    g_HeapDeferred[0] = NULL;
    g_HeapDeferred[1] = NULL;
    g_HeapLists.freeTail = g_HeapLists.freeHead;
}

// Frees the start of the allocation at ptr up to start and returns start.
// Returns ptr unchanged unless start is word aligned, inside the allocation
// and more than a block header past ptr.
void* HeapShrinkFront(void* ptr, void* start) {
    HeapBlock* block;
    HeapBlock* rest;
    HeapBlock* next;
    HeapBlock* link;
    s32 cut;

    block = (HeapBlock*)ptr - 1;
    cut = (u8*)start - (u8*)ptr;
    if (cut <= (s32)sizeof(HeapBlock) || cut >= block->size ||
        ((u32)start & 3)) {
        return ptr;
    }
    s_HeapBlockCount++;
    rest = (HeapBlock*)start - 1;
    rest->size = block->size - cut;
    block->size = sizeof(HeapBlock) - cut;
    next = block->next;
    rest->next = next;
    if (next != NULL) {
        next->prev = rest;
    }
    block->next = rest;
    rest->prev = block;
    link = block->listPrev;
    rest->listPrev = link;
    if (link != NULL) {
        link->listNext = rest;
    } else {
        g_HeapLists.used = rest;
    }
    link = block->listNext;
    rest->listNext = link;
    if (link != NULL) {
        link->listPrev = rest;
    }
    HeapFreeListInsert(block);
    HeapBlockMerge(block);
    return start;
}

// Shrinks the allocation at ptr to size bytes and frees the rest when it can
// hold a block header.
void* HeapShrink(void* ptr, s32 size) {
    HeapBlock* block;
    HeapBlock* rest;
    HeapBlock* next;
    s32 left;

    if (size > 0) {
        block = (HeapBlock*)ptr - 1;
        if (block->size < size) {
            return NULL;
        }
        left = block->size - size;
        if (left <= (s32)sizeof(HeapBlock)) {
            return ptr;
        }
        rest = (HeapBlock*)((u8*)block + (size + sizeof(HeapBlock)));
        rest->size = sizeof(HeapBlock) - left;
        s_HeapBlockCount++;
        block->size = size;
        next = block->next;
        rest->next = next;
        if (next != NULL) {
            next->prev = rest;
        }
        block->next = rest;
        rest->prev = block;
        HeapFreeListInsert(rest);
        HeapBlockMerge(rest);
        return ptr;
    }
    return NULL;
}

// Allocates size bytes from the start of the first free block that can hold
// them and puts the block at the head of the used list.
void* HeapAlloc(s32 size) {
    HeapBlock* block;
    HeapBlock* rest;
    HeapBlock* next;
    HeapBlock* link;
    HeapBlock* head;
    s32 left;

    if (size <= 0) {
        return NULL;
    }
    size = (size + 3) & ~3;
    for (block = g_HeapLists.freeHead; block != NULL; block = block->listNext) {
        left = -block->size - size;
        if (left < 0) {
            continue;
        }
        if (left > (s32)sizeof(HeapBlock)) {
            rest = (HeapBlock*)((u8*)block + (size + sizeof(HeapBlock)));
            rest->size = sizeof(HeapBlock) - left;
            s_HeapBlockCount++;
            next = block->next;
            rest->next = next;
            if (next != NULL) {
                next->prev = rest;
            }
            rest->prev = block;
            link = block->listPrev;
            block->next = rest;
            rest->listPrev = link;
            if (link != NULL) {
                link->listNext = rest;
            } else {
                g_HeapLists.freeHead = rest;
            }
            link = block->listNext;
            rest->listNext = link;
            if (link != NULL) {
                link->listPrev = rest;
            } else {
                g_HeapLists.freeTail = rest;
            }
        } else {
            left = 0;
            if (block->listPrev != NULL) {
                block->listPrev->listNext = block->listNext;
            } else {
                g_HeapLists.freeHead = block->listNext;
            }
            if (block->listNext != NULL) {
                block->listNext->listPrev = block->listPrev;
            } else {
                g_HeapLists.freeTail = block->listPrev;
            }
        }
        block->size = -block->size - left;
        head = g_HeapLists.used;
        block->listNext = head;
        if (head != NULL) {
            head->listPrev = block;
        }
        s_HeapAllocCount++;
        block->listPrev = NULL;
        g_HeapLists.used = block;
        return block + 1;
    }
    return NULL;
}

// Allocates size bytes from the end of the last free block that can hold
// them, searching the free list backwards.
void* HeapAllocTop(s32 size) {
    HeapBlock* block;
    HeapBlock* used;
    HeapBlock* next;
    HeapBlock* head;
    s32 free;
    s32 left;

    if (size <= 0) {
        return NULL;
    }
    size = (size + 3) & ~3;
    for (block = g_HeapLists.freeTail; block != NULL; block = block->listPrev) {
        free = -block->size;
        left = free - size;
        //! @bug An exact fit is skipped (HeapAlloc takes it): a request for
        //! all of a free block fails here unless another block is larger.
        if (left <= 0) {
            continue;
        }
        used = block;
        if (left > (s32)sizeof(HeapBlock)) {
            block->size = sizeof(HeapBlock) - left;
            s_HeapBlockCount++;
            used = (HeapBlock*)((u8*)block + left);
            used->size = size;
            next = block->next;
            used->next = next;
            if (next != NULL) {
                next->prev = used;
            }
            used->prev = block;
            block->next = used;
        } else {
            block->size = free;
            if (block->listNext != NULL) {
                block->listNext->listPrev = block->listPrev;
            } else {
                g_HeapLists.freeTail = block->listPrev;
            }
            if (used->listPrev != NULL) {
                used->listPrev->listNext = used->listNext;
            } else {
                g_HeapLists.freeHead = used->listNext;
            }
        }
        head = g_HeapLists.used;
        used->listNext = head;
        if (head != NULL) {
            head->listPrev = used;
        }
        s_HeapAllocCount++;
        used->listPrev = NULL;
        g_HeapLists.used = used;
        return used + 1;
    }
    return NULL;
}

// Frees the allocation at ptr after checking its links; returns its size, or
// 0 when a link is broken.
//! @bug A block already free (negative size) passes the checks, unlike in
//! HeapPtrCheck: its size turns positive, it is unlinked as if from the used
//! list (the free list's next block becomes the used list's head when it was
//! the first) and inserted into the free list again, so freeing twice
//! corrupts both lists.
s32 HeapFree(void* ptr) {
    HeapBlock* block;
    HeapBlock* prev;
    HeapBlock* next;
    s32 size;

    if (ptr == NULL) {
        return 0;
    }
    block = (HeapBlock*)ptr - 1;
    size = block->size;
    prev = block->listPrev;
    next = block->listNext;
    if (size == 0) {
        return 0;
    }
    if ((block->prev != NULL) && (block->prev->next != block)) {
        return 0;
    }
    if ((block->next != NULL) && (block->next->prev != block)) {
        return 0;
    }
    if ((block->listPrev != NULL) && (block->listPrev->listNext != block)) {
        return 0;
    }
    if ((block->listNext != NULL) && (block->listNext->listPrev != block)) {
        return 0;
    }
    block->size = -size;
    if (prev != NULL) {
        prev->listNext = next;
    } else {
        g_HeapLists.used = next;
    }
    if (next != NULL) {
        next->listPrev = prev;
    }
    s_HeapAllocCount--;
    HeapFreeListInsert(block);
    HeapBlockMerge(block);
    return size;
}

// Frees the blocks HeapFreeDeferred queued while this draw buffer was last
// built. main and LevelLoadingScreen call it right after FrameBeginSwapOt, so
// the GPU has finished with their packets.
void HeapFlushDeferred(void) {
    HeapBlock* block;
    HeapBlock* next;

    for (block = g_HeapDeferred[g_DrawBufferIndex]; block != NULL;
         block = next) {
        next = block->listNext;
        block->size = -block->size;
        s_HeapAllocCount--;
        HeapFreeListInsert(block);
        HeapBlockMerge(block);
    }
    g_HeapDeferred[g_DrawBufferIndex] = NULL;
}

// Queues a used block (a packet buffer) to be freed when this draw buffer is
// built again, two frames later; returns its size, or 0 when it is not on
// the used list.
s32 HeapFreeDeferred(void* ptr) {
    HeapBlock* block;
    HeapBlock* cur;
    HeapBlock* prev;
    HeapBlock* next;

    if (ptr == NULL) {
        return 0;
    }
    block = (HeapBlock*)ptr - 1;
    for (cur = g_HeapLists.used; cur != NULL; cur = cur->listNext) {
        if (cur == block) {
            prev = cur->listPrev;
            next = cur->listNext;
            if (prev != NULL) {
                prev->listNext = next;
            } else {
                g_HeapLists.used = next;
            }
            if (next != NULL) {
                next->listPrev = prev;
            }
            cur->listNext = g_HeapDeferred[g_DrawBufferIndex];
            g_HeapDeferred[g_DrawBufferIndex] = cur;
            return cur->size;
        }
    }
    return 0;
}

u32 HeapFreeBytes(void) {
    HeapBlock* block;
    u32 total = 0;

    for (block = g_HeapLists.freeHead; block != NULL; block = block->listNext) {
        total -= block->size;
    }
    return total;
}

// Nothing calls it.
s32 HeapLargestFree(void) {
    HeapBlock* block = g_HeapLists.freeHead;
    s32 min = 0;

    while (block != NULL) {
        s32 size = block->size;

        if (size < min) {
            min = size;
        }
        block = block->listNext;
    }
    return -min;
}

// Walks the address chain and does nothing else: a debug walk whose body is
// compiled out. Nothing calls it.
void HeapWalk(void) {
    HeapBlock* block = g_HeapBase;

    if (block != NULL) {
        do {
            block = block->next;
        } while (block != NULL);
    }
}

s32 HeapTotalBytes(void) { return HEAP_END - (s32)g_HeapBase; }

s32 HeapAllocCount(void) { return s_HeapAllocCount; }

void OrderingTablesAlloc(void) {
    g_OrderingTables[0] = HeapAlloc(OT_LENGTH * sizeof(u32));
    g_OrderingTables[1] = HeapAlloc(OT_LENGTH * sizeof(u32));
}

// Sets up the screen: the parameters of D_80081258, the GTE geometry, the two
// frame buffers of g_FrameEnvs (side by side when interlaced at 480 lines, one
// above the other otherwise) and the VRAM allocator. Both callers pass 16 as
// the third argument, which it never reads.
void ScreenInit(u16 width, u16 height, s32 unused) {
    u32 h;
    s32 interlace;
    s32 i;

    if (height == 480) {
        h = 240;
        interlace = 1;
    } else {
        h = height;
        interlace = 0;
    }
    D_80081258.unk0 = width;
    D_80081258.unk4 = width >> 1;
    D_80081258.unk6 = h >> 1;
    D_80081258.unkC = width - 1;
    D_80081258.unkE = height - 1;
    D_80081258.unk10 = 0x19;
    D_80081258.unk14 = 0x3FF;
    D_80081258.unk18 = 0x5000;
    D_80081258.unk2 = height;
    D_80081258.unk8 = 0;
    D_80081258.unkA = 0;
    switch (width) {
    case 320:
    default:
        D_80081258.unk1C = 0x105;
        break;
    case 512:
        D_80081258.unk1C = 0x1A2;
        break;
    case 640:
        D_80081258.unk1C = 0x20A;
        break;
    }
    func_800242D8(0x30, 0x24);
    gte_SetGeomOffset(D_80081258.unk4, D_80081258.unk6);
    gte_SetGeomScreen(D_80081258.unk1C);
    if (interlace) {
        SetDefDrawEnv(&g_FrameEnvs[0].draw, 0, 0, width, h);
        SetDefDispEnv(&g_FrameEnvs[0].disp, width, 0, width, h);
        SetDefDrawEnv(&g_FrameEnvs[1].draw, width, 0, width, h);
        SetDefDispEnv(&g_FrameEnvs[1].disp, 0, 0, width, h);
    } else {
        SetDefDrawEnv(&g_FrameEnvs[0].draw, 0, 0, width, h);
        SetDefDispEnv(&g_FrameEnvs[0].disp, 0, 0x100, width, h);
        SetDefDrawEnv(&g_FrameEnvs[1].draw, 0, 0x100, width, h);
        SetDefDispEnv(&g_FrameEnvs[1].disp, 0, 0, width, h);
    }
    for (i = 0; i < 2; i++) {
        g_FrameEnvs[i].draw.tpage = width >> 6;
        g_FrameEnvs[i].draw.dtd = 1;
        g_FrameEnvs[i].draw.dfe = 0;
        g_FrameEnvs[i].draw.isbg = 0;
        g_FrameEnvs[i].draw.r0 = 0;
        g_FrameEnvs[i].draw.g0 = 0;
        g_FrameEnvs[i].draw.b0 = 0;
        g_FrameEnvs[i].disp.isinter = interlace;
        g_FrameEnvs[i].disp.isrgb24 = 0;
    }
    g_QuakeStrength = 0;
    VramClear();
    VramReset(width);
}
