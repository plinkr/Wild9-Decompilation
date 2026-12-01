// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "gte.h"

typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} func_80021520_Matrix;

typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
    s32 pad;
} func_80021520_Vector;

// The matrix being built, always read through the global pointer.
#define MAT ((func_80021520_Matrix*)D_80077BA4)

void func_80021520(void* arg0) {
    func_80021520_Vector a;
    func_80021520_Vector out;
    func_80021520_Vector b;
    func_80021520_Matrix tm;
    func_80021520_Vector d;
    u8* obj;
    s32 yaw;
    s32 pitch;
    s32 f;
    s32 q;
    s32 z;
    u8* p;

    if (arg0 != NULL && M2C_FIELD(arg0, u16*, 0xE) == 1) {
        obj = M2C_FIELD(arg0, u8**, 0x10);
        pitch = (M2C_FIELD(obj, s16*, 4) + D_8006C3A0[0]) & 0xFFF;
        yaw = (M2C_FIELD(obj, s16*, 6) + D_8006C3A0[1]) & 0xFFF;
        D_80077BA4 = (u8*)arg0 + 0x18;
        D_80077B38 = obj;
        MAT->m[0][0] = 0x1000;
        MAT->m[0][1] = 0;
        MAT->m[0][2] = 0;
        MAT->m[1][0] = 0;
        MAT->m[1][1] = 0x1000;
        MAT->m[1][2] = 0;
        MAT->m[2][0] = 0;
        MAT->m[2][1] = 0;
        MAT->m[2][2] = 0x1000;
        MAT->pad = 0;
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
                t = MAT->m[0][0];
                MAT->m[0][0] = (t * c + MAT->m[2][0] * s) >> 12;
                MAT->m[2][0] = (MAT->m[2][0] * c - t * s) >> 12;
                t = MAT->m[0][1];
                MAT->m[0][1] = (t * c + MAT->m[2][1] * s) >> 12;
                MAT->m[2][1] = (MAT->m[2][1] * c - t * s) >> 12;
                t = MAT->m[0][2];
                MAT->m[0][2] = (t * c + MAT->m[2][2] * s) >> 12;
                MAT->m[2][2] = (MAT->m[2][2] * c - t * s) >> 12;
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
                t = MAT->m[1][0];
                MAT->m[1][0] = (t * c - MAT->m[2][0] * s) >> 12;
                MAT->m[2][0] = (t * s + MAT->m[2][0] * c) >> 12;
                t = MAT->m[1][1];
                MAT->m[1][1] = (t * c - MAT->m[2][1] * s) >> 12;
                MAT->m[2][1] = (t * s + MAT->m[2][1] * c) >> 12;
                t = MAT->m[1][2];
                MAT->m[1][2] = (t * c - MAT->m[2][2] * s) >> 12;
                MAT->m[2][2] = (t * s + MAT->m[2][2] * c) >> 12;
            }
        }
        {
            s32 ang;
            s32 sc;
            s32 s;
            s32 c;
            s32 t;

            ang = M2C_FIELD(D_80077B38, u16*, 8) & 0xFFF;
            if (ang != 0) {
                sc = D_8006FE08[ang];
                s = sc >> 16;
                c = (s16)sc;
                t = MAT->m[0][0];
                MAT->m[0][0] = (t * c - MAT->m[1][0] * s) >> 12;
                MAT->m[1][0] = (t * s + MAT->m[1][0] * c) >> 12;
                t = MAT->m[0][1];
                MAT->m[0][1] = (t * c - MAT->m[1][1] * s) >> 12;
                MAT->m[1][1] = (t * s + MAT->m[1][1] * c) >> 12;
                t = MAT->m[0][2];
                MAT->m[0][2] = (t * c - MAT->m[1][2] * s) >> 12;
                MAT->m[1][2] = (t * s + MAT->m[1][2] * c) >> 12;
            }
        }
        a.vx = M2C_FIELD(obj, s32*, 0x18) >> 1;
        a.vy = (M2C_FIELD(obj, s32*, 0x1C) >> 1) -
               (M2C_FIELD(obj, s32*, 0x4C) << 12);
        a.vz = M2C_FIELD(obj, s32*, 0x20) >> 1;
        b.vx = M2C_FIELD(obj, s32*, 0xC) >> 1;
        b.vy = (M2C_FIELD(obj, s32*, 0x10) + (D_8006C394[1] << 12)) >> 1;
        b.vz = (M2C_FIELD(obj, s32*, 0x14) + (D_8006C394[2] << 12)) >> 1;
        gte_SetRotMatrix(D_80077BA4);
        func_80024240(&a, &out);
        MAT->t[0] = (-b.vx - out.vx) >> 11;
        MAT->t[1] = (-b.vy - out.vy) >> 11;
        MAT->t[2] = (-b.vz - out.vz) >> 11;
        MAT->t[1] += D_80077A58;
        tm.m[0][0] = MAT->m[0][0];
        tm.m[0][1] = MAT->m[1][0];
        tm.m[0][2] = MAT->m[2][0];
        tm.m[1][0] = MAT->m[0][1];
        tm.m[1][1] = MAT->m[1][1];
        tm.m[1][2] = MAT->m[2][1];
        tm.m[2][0] = MAT->m[0][2];
        tm.m[2][1] = MAT->m[1][2];
        tm.m[2][2] = MAT->m[2][2];
        gte_SetRotMatrix(&tm);
        func_80024240(&b, &out);
        D_8007F6F0[0] = (out.vx + a.vx) * 2;
        D_8007F6F0[1] = (out.vy + a.vy) * 2;
        D_8007F6F0[2] = (out.vz + a.vz) * 2;
        if (D_80081258[0] > 0x140) {
            MAT->m[0][0] = func_80024300(0x1000, MAT->m[0][0], 12);
            MAT->m[0][1] = func_80024300(0x1000, MAT->m[0][1], 12);
            MAT->m[0][2] = func_80024300(0x1000, MAT->m[0][2], 12);
            MAT->m[1][0] = func_80024300(0xA00, MAT->m[1][0], 12);
            MAT->m[1][1] = func_80024300(0xA00, MAT->m[1][1], 12);
            MAT->m[1][2] = func_80024300(0xA00, MAT->m[1][2], 12);
            MAT->m[2][0] = func_80024300(0x1000, MAT->m[2][0], 12);
            MAT->m[2][1] = func_80024300(0x1000, MAT->m[2][1], 12);
            MAT->m[2][2] = func_80024300(0x1000, MAT->m[2][2], 12);
            MAT->t[0] = func_80024300(0x1000, MAT->t[0], 12);
            MAT->t[1] = func_80024300(0xA00, MAT->t[1], 12);
            MAT->t[2] = func_80024300(0x1000, MAT->t[2], 12);
        }
        func_80021F94();
        func_800226C4();
        MAT->t[0] += D_8007D400[0];
        MAT->t[1] += D_8007D400[1];
        MAT->t[2] += D_8007D400[2];
        if (D_80077938 != NULL) {
            p = M2C_FIELD(D_80077938, u8**, 0x10);
            d.vx = (M2C_FIELD(p, s32*, 0x2EC) - D_8007CDC8[0]) >> 12;
            d.vy = (M2C_FIELD(p, s32*, 0x2F0) - D_8007CDC8[1]) >> 12;
            d.vz = (M2C_FIELD(p, s32*, 0x2F4) - D_8007CDC8[2]) >> 12;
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
        MAT->t[0] += (D_8006C388[0] * f) >> 12;
        q = (D_8006C388[1] * f) >> 12;
        MAT->t[1] += q;
        MAT->t[2] += (D_8006C388[2] * f) >> 12;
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
        func_80022258(obj, D_80077938);
        MAT->t[2] += M2C_FIELD(obj, s32*, 0x50);
        MAT->t[2] += D_8007766C;
        f = M2C_FIELD(obj, s32*, 0x48);
        z = (b.vz >> 12) + M2C_FIELD(obj, s32*, 0x50) + D_8007766C;
        q = z;
        if (z < 0) {
            // !FAKE: hides q == z from CSE so the negation reads q.
            __asm__("" : "=r"(q) : "0"(q));
            q = -q;
        }
        if (q < 0x401) {
            q = 0x400;
        }
        if (q < 0x658) {
            f = f * (q - 600) / 1024;
        }
        // !FAKE: reusing z makes it outlive q, so CSE keeps the abs test on z.
        z = D_8006FE08[(yaw - M2C_FIELD(obj, s16*, 0xA)) & 0xFFF] >> 16;
        f = (f * z) >> 12;
        MAT->t[0] += f;
        gte_SetLightMatrix(D_80077BA4);
    } else {
        D_80077558 += 1;
    }
}

#undef MAT
