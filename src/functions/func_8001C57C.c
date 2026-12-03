// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

// CdReadyCallback handler: copies each sector of the file D_8007B1A0 into
// D_80077B80 and stops the drive when done or out of sequence.
void func_8001C57C(u8 intr, u8* result) {
    CdlLOC header[3];
    s32 pos;

    if (!(D_80077894 & 3)) {
        if (intr == 1) {
            CdGetSector((u8*)header, 3);
            pos = CdPosToInt(header);
            if (pos !=
                CdPosToInt(&D_8007B1A0.pos) + ((D_80077BB4 + 0x7FF) >> 11)) {
                D_80077894 |= 2;
            } else {
                CdGetSector(D_80077B80 + D_80077BB4, 0x200);
                D_80077BB4 += 0x800;
            }
        } else {
            D_80077894 |= 2;
        }
        if (D_80077BB4 >= D_800777DC) {
            D_80077894 |= 1;
        }
        if (!(D_80077894 & 3)) {
            return;
        }
    }
    if (!(D_80077894 & 4)) {
        CdControl(9, NULL, NULL);
        D_80077894 |= 4;
    }
}
