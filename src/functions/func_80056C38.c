// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "heap.h"

// Opens movie `index` of D_80074078: allocates the player state, starts the
// stream and decodes the first frame. Returns 0 on failure.
s32 func_80056C38(s32 index) {
    CdlFILE file;
    RECT rect;
    char name[32];
    s32 mode;
    D_80074078_Entry* entry;
    s32 i;

    if (index >= 8) {
        return 0;
    }
    if ((D_80077AA0 = HeapAlloc(sizeof(D_80077AA0_Movie))) == NULL) {
        return 0;
    }
    D_80077AA0->unk3C = NULL;
    D_80077AA0->unk40 = NULL;
    D_80077AA0->vlcbuf[0] = NULL;
    D_80077AA0->vlcbuf[1] = NULL;
    D_80077AA0->imgbuf[0] = NULL;
    D_80077AA0->imgbuf[1] = NULL;
    if ((D_80077AA0->unk3C = HeapAlloc(0x10000)) == NULL) {
        return 0;
    }
    if ((D_80077AA0->unk40 = HeapAlloc(0x11000)) == NULL) {
        return 0;
    }
    DecDCTvlcBuild(D_80077AA0->unk40);
    entry = &D_80074078[index];
    D_80077AA0->unk60 = index;
    D_80077AA0->unk44 = 1;
    for (i = 0; i < 31; i++) {
        if (entry->name[i] == '\0') {
            break;
        }
        name[i] = entry->name[i];
    }
    name[i] = '\0';
    if (CdSearchFile(&file, name) == NULL) {
        return 0;
    }
    if (!func_80056B28(D_80077AA0, entry)) {
        return 0;
    }
    DecDCTReset(0);
    DecDCToutCallback(func_80056740);
    StSetRing(D_80077AA0->unk3C, 32);
    StSetStream(entry->mode, entry->unkC, -1, NULL, NULL);
    mode = 0x140;
    if (entry->unk8 != 0) {
        mode = 0x1C0;
    }
    while (CdControl(0xE, (u8*)&mode, NULL) == 0) {
    }
    VSync(3);
    while (CdControl(2, (u8*)&file.pos, NULL) == 0) {
    }
    VSync(3);
    while (CdRead2(mode) == 0) {
    }
    func_80056A90(D_80077AA0, entry);
    D_80077AA0->unk48 = 0;
    rect.x = 0;
    rect.y = 0;
    rect.w = entry->unk1C * 3 / 2;
    rect.h = entry->unk20 * 2;
    ClearImage(&rect, 0, 0, (entry->mode ^ 1) << 6);
    D_80077AA0->unk64 = entry->unk24;
    return 1;
}
