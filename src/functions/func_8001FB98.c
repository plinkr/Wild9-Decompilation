// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

// Loads entry `index` of the level archive `name` and hands each chunk up to
// "EXIT" to func_8001FD54. The chunks that stay in memory are moved to the
// start of the buffer, which is then shrunk to them; the others are used in
// place. Returns 0 when the file cannot be read.
s32 func_8001FB98(u8* name, s32* offsets, s32 index) {
    u8* data;
    func_8001FD54_Chunk* chunk;
    func_8001FD54_Chunk* next;
    func_8001FD54_Chunk header;
    s32 kept;
    s32 result;

    D_80077A54 = name;
    D_8007757C = index;
    data = func_8001D04C(name, offsets, index);
    if (data == NULL) {
        return 0;
    }
    while ((result = func_8001D1B4()) == 0) {
    }
    kept = 0;
    if (result < 0) {
        func_8001EA44(data);
        return 0;
    }
    for (chunk = (func_8001FD54_Chunk*)data; chunk->tag != 0x45584954; // EXIT
         chunk = next) {
        next = (func_8001FD54_Chunk*)((u8*)chunk + chunk->size);
        D_80077A48 = &header;
        header = *chunk;
        D_80077AA8 = next;
        switch (header.tag) {
        case 0x534E4244: // SNBD
        case 0x454E5432: // ENT2
        case 0x56444154: // VDAT
        case 0x544D4150: // TMAP
        case 0x57524C44: // WRLD
            func_8001FD54(&header, chunk + 1);
            break;
        case 0x43414948: // CAIH
            break;
        default:
            func_8001FA28(data + kept, chunk + 1,
                          header.size - sizeof(func_8001FD54_Chunk));
            func_8001FD54(&header, data + kept);
            kept += header.size - sizeof(func_8001FD54_Chunk);
            break;
        }
    }
    if (kept == 0) {
        func_8001EA44(data);
    } else {
        func_8001E710(data, kept);
    }
    return 1;
}
