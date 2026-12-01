// SPDX-License-Identifier: AGPL-3.0-or-later
// https://decomp.me/scratch/G8ipC

#include "types.h"
#include "functions.h"
#include "globals.h"

static inline void func_80010E18_Write(s32 fd) {
    s32 len;
    s32 done;

    len = 0;
    while (D_8007C7A8[len] != 0) {
        len++;
    }
    done = 0;
    do {
        done += PCwrite(fd, (char*)&D_8007C7A8[done], len - done);
    } while (done != len);
}

void func_80010E18(void) {
    s32 i;
    s32 fd;
    s32 j;
    func_80019718_Anim* anim;
    func_80019718_Frame* frame;
    func_80019718_Key* key;

    if (D_80077B1C != NULL) {
        fd = PCcreat(D_800683E8, 0);
        if (fd != -1) {
            sprintf(D_8007C7A8, D_800683F8);
            func_80010E18_Write(fd);
            anim = D_80077B1C;
            for (i = 0; i < D_8007786C; i++, anim++) {
                frame = anim->unk4;
                key = anim->unkC;
                for (j = 0; j < anim->unk0; j++, frame++, key++) {
                    if (j == 0 || j == anim->unk0 - 1 ||
                        (func_80010B00(key - 1, frame - 1) == 0 &&
                         !(frame->unkF & 1))) {
                        sprintf(D_8007C7A8, D_80068420, anim->unk2,
                                frame->unk1C, key->unk2, key->unk4, key->unkE,
                                (key->unk10 - frame->unk8) & 0xFFF);
                        func_80010E18_Write(fd);
                    }
                }
                sprintf(D_8007C7A8, D_800774C8);
                func_80010E18_Write(fd);
            }
            while (PCclose(fd) < 0) {
            }
        }
    }
}
