// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "gte.h"
#include "world.h"

void func_80021520(Entity* arg0) {
    VECTOR a;
    VECTOR out;
    VECTOR b;
    MATRIX tm;
    VECTOR d;
    CameraEntityData* obj;
    s32 yaw;
    s32 pitch;
    s32 f;
    s32 q;
    EntityData* p;

    if (arg0 != NULL && arg0->unkC.half[1] == 1) {
        obj = arg0->data;
        pitch = (obj->unk4 + D_8006C3A0[0]) & 0xFFF;
        yaw = (obj->unk6 + D_8006C3A0[1]) & 0xFFF;
        g_CameraMatrix = &arg0->matrix;
        D_80077B38 = obj;
        g_CameraMatrix->m[0][0] = 0x1000;
        g_CameraMatrix->m[0][1] = 0;
        g_CameraMatrix->m[0][2] = 0;
        g_CameraMatrix->m[1][0] = 0;
        g_CameraMatrix->m[1][1] = 0x1000;
        g_CameraMatrix->m[1][2] = 0;
        g_CameraMatrix->m[2][0] = 0;
        g_CameraMatrix->m[2][1] = 0;
        g_CameraMatrix->m[2][2] = 0x1000;
        g_CameraMatrix->pad = 0;
        {
            s32 ang;
            s32 sc;
            s32 s;
            s32 c;
            s32 t;

            ang = -yaw & 0xFFF;
            if (ang != 0) {
                sc = D_8006FE08[ang];
                s = sc >> 16;
                c = (s16)sc;
                t = g_CameraMatrix->m[0][0];
                g_CameraMatrix->m[0][0] =
                    (t * c + g_CameraMatrix->m[2][0] * s) >> 12;
                g_CameraMatrix->m[2][0] =
                    (g_CameraMatrix->m[2][0] * c - t * s) >> 12;
                t = g_CameraMatrix->m[0][1];
                g_CameraMatrix->m[0][1] =
                    (t * c + g_CameraMatrix->m[2][1] * s) >> 12;
                g_CameraMatrix->m[2][1] =
                    (g_CameraMatrix->m[2][1] * c - t * s) >> 12;
                t = g_CameraMatrix->m[0][2];
                g_CameraMatrix->m[0][2] =
                    (t * c + g_CameraMatrix->m[2][2] * s) >> 12;
                g_CameraMatrix->m[2][2] =
                    (g_CameraMatrix->m[2][2] * c - t * s) >> 12;
            }
        }
        {
            s32 ang;
            s32 sc;
            s32 s;
            s32 c;
            s32 t;

            ang = (D_8007799C - pitch) & 0xFFF;
            if (ang != 0) {
                sc = D_8006FE08[ang];
                s = sc >> 16;
                c = (s16)sc;
                t = g_CameraMatrix->m[1][0];
                g_CameraMatrix->m[1][0] =
                    (t * c - g_CameraMatrix->m[2][0] * s) >> 12;
                g_CameraMatrix->m[2][0] =
                    (t * s + g_CameraMatrix->m[2][0] * c) >> 12;
                t = g_CameraMatrix->m[1][1];
                g_CameraMatrix->m[1][1] =
                    (t * c - g_CameraMatrix->m[2][1] * s) >> 12;
                g_CameraMatrix->m[2][1] =
                    (t * s + g_CameraMatrix->m[2][1] * c) >> 12;
                t = g_CameraMatrix->m[1][2];
                g_CameraMatrix->m[1][2] =
                    (t * c - g_CameraMatrix->m[2][2] * s) >> 12;
                g_CameraMatrix->m[2][2] =
                    (t * s + g_CameraMatrix->m[2][2] * c) >> 12;
            }
        }
        {
            s32 ang;
            s32 sc;
            s32 s;
            s32 c;
            s32 t;

            ang = D_80077B38->unk8 & 0xFFF;
            if (ang != 0) {
                sc = D_8006FE08[ang];
                s = sc >> 16;
                c = (s16)sc;
                t = g_CameraMatrix->m[0][0];
                g_CameraMatrix->m[0][0] =
                    (t * c - g_CameraMatrix->m[1][0] * s) >> 12;
                g_CameraMatrix->m[1][0] =
                    (t * s + g_CameraMatrix->m[1][0] * c) >> 12;
                t = g_CameraMatrix->m[0][1];
                g_CameraMatrix->m[0][1] =
                    (t * c - g_CameraMatrix->m[1][1] * s) >> 12;
                g_CameraMatrix->m[1][1] =
                    (t * s + g_CameraMatrix->m[1][1] * c) >> 12;
                t = g_CameraMatrix->m[0][2];
                g_CameraMatrix->m[0][2] =
                    (t * c - g_CameraMatrix->m[1][2] * s) >> 12;
                g_CameraMatrix->m[1][2] =
                    (t * s + g_CameraMatrix->m[1][2] * c) >> 12;
            }
        }
        a.vx = obj->unk18 >> 1;
        a.vy = (obj->unk1C >> 1) - (obj->unk48[1] << 12);
        a.vz = obj->unk20 >> 1;
        b.vx = obj->unkC >> 1;
        b.vy = (obj->unk10 + (D_8006C394[1] << 12)) >> 1;
        b.vz = (obj->unk14 + (D_8006C394[2] << 12)) >> 1;
        gte_SetRotMatrix(g_CameraMatrix);
        func_80024240(&a, &out);
        g_CameraMatrix->t[0] = (-b.vx - out.vx) >> 11;
        g_CameraMatrix->t[1] = (-b.vy - out.vy) >> 11;
        g_CameraMatrix->t[2] = (-b.vz - out.vz) >> 11;
        g_CameraMatrix->t[1] += D_80077A58;
        tm.m[0][0] = g_CameraMatrix->m[0][0];
        tm.m[0][1] = g_CameraMatrix->m[1][0];
        tm.m[0][2] = g_CameraMatrix->m[2][0];
        tm.m[1][0] = g_CameraMatrix->m[0][1];
        tm.m[1][1] = g_CameraMatrix->m[1][1];
        tm.m[1][2] = g_CameraMatrix->m[2][1];
        tm.m[2][0] = g_CameraMatrix->m[0][2];
        tm.m[2][1] = g_CameraMatrix->m[1][2];
        tm.m[2][2] = g_CameraMatrix->m[2][2];
        gte_SetRotMatrix(&tm);
        func_80024240(&b, &out);
        D_8007F6F0[0] = (out.vx + a.vx) * 2;
        D_8007F6F0[1] = (out.vy + a.vy) * 2;
        D_8007F6F0[2] = (out.vz + a.vz) * 2;
        if (D_80081258.unk0 > 0x140) {
            g_CameraMatrix->m[0][0] =
                func_80024300(0x1000, g_CameraMatrix->m[0][0], 12);
            g_CameraMatrix->m[0][1] =
                func_80024300(0x1000, g_CameraMatrix->m[0][1], 12);
            g_CameraMatrix->m[0][2] =
                func_80024300(0x1000, g_CameraMatrix->m[0][2], 12);
            g_CameraMatrix->m[1][0] =
                func_80024300(0xA00, g_CameraMatrix->m[1][0], 12);
            g_CameraMatrix->m[1][1] =
                func_80024300(0xA00, g_CameraMatrix->m[1][1], 12);
            g_CameraMatrix->m[1][2] =
                func_80024300(0xA00, g_CameraMatrix->m[1][2], 12);
            g_CameraMatrix->m[2][0] =
                func_80024300(0x1000, g_CameraMatrix->m[2][0], 12);
            g_CameraMatrix->m[2][1] =
                func_80024300(0x1000, g_CameraMatrix->m[2][1], 12);
            g_CameraMatrix->m[2][2] =
                func_80024300(0x1000, g_CameraMatrix->m[2][2], 12);
            g_CameraMatrix->t[0] =
                func_80024300(0x1000, g_CameraMatrix->t[0], 12);
            g_CameraMatrix->t[1] =
                func_80024300(0xA00, g_CameraMatrix->t[1], 12);
            g_CameraMatrix->t[2] =
                func_80024300(0x1000, g_CameraMatrix->t[2], 12);
        }
        func_80021F94();
        func_800226C4();
        g_CameraMatrix->t[0] += D_8007D400[0];
        g_CameraMatrix->t[1] += D_8007D400[1];
        g_CameraMatrix->t[2] += D_8007D400[2];
        if (g_PlayerEntity != NULL) {
            p = g_PlayerEntity->data;
            d.vx = (p->pathState.x - D_8007CDC8[0]) >> 12;
            d.vy = (p->pathState.y - D_8007CDC8[1]) >> 12;
            d.vz = (p->pathState.z - D_8007CDC8[2]) >> 12;
            f = func_80027CA8(&d);
            if (f < 2000) {
                f = 0x1000;
            }
            if (f > 12000) {
                f = 0;
            } else {
                f = ((14000 - f) << 12) / 10000;
            }
        } else {
            f = 0x1000;
        }
        g_CameraMatrix->t[0] += (D_8006C388[0] * f) >> 12;
        q = (D_8006C388[1] * f) >> 12;
        g_CameraMatrix->t[1] += q;
        g_CameraMatrix->t[2] += (D_8006C388[2] * f) >> 12;
        if (q > 10) {
            q *= 4;
            if (q > 0xFF) {
                q = 0xFF;
            }
            if (D_8007758C != 0) {
                func_8001DA34(0, 12, q);
                D_80077590 = 1;
            }
            if (q > 200) {
                q = 200;
            }
            if (D_80077590 != 0) {
                func_8001DA70(0, 3, q);
            }
        } else {
            D_80077590 = 0;
        }
        D_8007758C = 0;
        func_80022258(obj, g_PlayerEntity);
        g_CameraMatrix->t[2] += obj->unk48[2];
        g_CameraMatrix->t[2] += D_8007766C;
        f = obj->unk48[0];
        q = ABS((b.vz >> 12) + obj->unk48[2] + D_8007766C);
        if (q < 0x401) {
            q = 0x400;
        }
        if (q < 0x658) {
            f = f * (q - 600) / 1024;
        }
        f = (f * D_8006FE08_HI((yaw - obj->unkA) & 0xFFF)) >> 12;
        g_CameraMatrix->t[0] += f;
        gte_SetLightMatrix(g_CameraMatrix);
    } else {
        D_80077558 += 1;
    }
}

#undef MAT
