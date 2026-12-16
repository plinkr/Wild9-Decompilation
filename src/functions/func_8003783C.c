// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "script.h"

s32 func_8003783C(ScriptCtx* ctx) {
    Entity* ent = ctx->unk44;
    Particle* node = ent->sprite;
    u8 mode = func_8003BE8C_inline();
    s32 value = func_8003BF48_inline();
    SpriteSheet* sheet;

    // The ROM tests the node twice: once as read before the stream bytes,
    // once re-read after them (the stores make CSE keep both).
    if (node != NULL && ent->sprite != NULL) {
        if (mode & 0x80) {
            value = ctx->unk8[value];
        }
        switch (mode & 0x7F) {
        case 0:
            ent->sprite->sprite->flags = value;
            break;
        case 1:
            ent->sprite->rotX = value;
            break;
        case 2:
            ent->sprite->rotY = value;
            break;
        case 3:
            ent->sprite->rotZ = value;
            break;
        case 4:
            ent->sprite->sprite->scale = value;
            break;
        case 5:
            ent->sprite->sprite->scaleY = value;
            break;
        case 6:
            ent->sprite->color.c.r = value;
            break;
        case 7:
            ent->sprite->color.c.g = value;
            break;
        case 8:
            ent->sprite->color.c.b = value;
            break;
        case 9:
            ent->sprite->sprite->frameStep = value;
            break;
        case 10:
            ent->sprite->x = value << 12;
            break;
        case 11:
            ent->sprite->y = value << 12;
            break;
        case 12:
            ent->sprite->z = value << 12;
            break;
        case 13:
            sheet = ent->sprite->sprite->sheet;
            if (sheet != NULL && value >= sheet->frameCount) {
                value = sheet->frameCount - 1;
            }
            ent->sprite->sprite->frame = value;
            ent->sprite->sprite->framePos = value << 8;
            break;
        }
    }
    return 1;
}
