// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

void func_80020894(D_80077968_Node* mesh, u16* colors) {
    func_8001FD54_Face* face;
    s32 i;
    s32 j;
    s32 count;

    face = mesh->faces;
    mesh->unk8 |= 0x2000;
    for (i = 0; i < mesh->unkA; i++) {
        count = (face->flags & 1) ? 4 : 3;
        if (face->flags & 4) {
            for (j = 0; j < count; j++) {
                colors[j] |= 0x8000;
            }
        } else {
            for (j = 0; j < count; j++) {
                colors[j] &= 0x7FFF;
            }
        }
        colors += count;
        if (face->flags & 1) {
            face = (func_8001FD54_Face*)((func_8001FD54_Quad*)face + 1);
        } else {
            face++;
        }
    }
}
