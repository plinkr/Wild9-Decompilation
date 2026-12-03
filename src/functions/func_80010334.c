// SPDX-License-Identifier: AGPL-3.0-or-later
// https://decomp.me/scratch/EyxOb

#include "types.h"
#include "functions.h"
#include "func_types.h"
#include "globals.h"

void func_80010334(void) {
    D_8007B350_Type* object;
    s32 one;
    s32 minusOne;
    register s32* spSave asm("sp");
    s32 result;
    s32 two;
    s32 t1;

    __main();
    ResetCallback();
    SetDispMask(0);
    CdInit();
    func_8005515C();
    ResetGraph(0);
    func_80055200();
    func_8001DE60(0);
    func_8001DA00();
    func_8004EB38();
    InitGeom();
    func_8001F660();

    D_80077484 = 0;
    {
        register s32 fparg asm("a0") = (s32)func_800100CC;
        __asm__ volatile("" : "+r"(fparg));
        VSyncCallback((void (*)(void))fparg);
    }
    DrawSyncCallback(func_800101A4);
    func_800550DC();
    object = &D_8007B350.vars;
    __asm__ volatile("" : "+r"(object));
    __asm__("" : "=r"(t1) : "0"(1) : "memory");
    object->unkC = 4;
    object->unk14 = 0x100;
    object->unk10 = 0x100;
    object->unk64 = 2;
    object->unk18 = t1;
    object->unk50 = -1;
    object->unk2C = t1;

    func_8005706C(3);
    func_8005706C(5);
    func_8005706C(4);

    D_80077484 = 0;
    D_80077978 = 0;
    D_800779A8 = 0;
    object->unk4 = 0x11;
    func_80015224();

    D_80077484 = 0;
    D_80077978 = 0;
    D_800779A8 = 0;
    object->unk4 = 0x28;
    func_80015224();

    object->unk4 = 0x29;
    object->unk4 = 0x29;
    D_8007C788[0].unk0 = 0;
    D_8007C788[0].unk4 = 0;

    while (1) {
        one = 1;
        minusOne = -1;
        SetDispMask(0);
        func_80055100();

        D_80077484 = 0;
        D_80077978 = 0;
        D_800779A8 = 0;
        D_80077484 = 0;
        D_80077978 = 0;
        D_800779A8 = 0;
        func_80015224();

        D_800774C4 = one;
        func_80055100();
        func_80055138();
        func_8001F78C();
        D_80077478 = minusOne;

        if (func_8001576C() == 0) {
            D_800774C4 = 0;
            DrawSync(0);
            continue;
        }

        D_80077A74 = -2;
        D_800774C4 = 0;
        D_8007C788[0].unk0 = 0;
        D_8007C788[0].unk4 = 0;
        func_8001DE60(1);
        D_80077670 = 0;
        DrawSync(0);
        ((F576C4)VSync)(0);

        if (object->unk34 == 0x29) {
            D_8007754C = 0;
        } else {
            func_8001D89C();
        }

        SetDispMask(1);
        {
            register s32* scratch asm("t0");
            register s32* addr asm("a2");
            addr = (s32*)0x1F8003FC;
            __asm__ volatile("" : "+r"(addr));
            scratch = addr;
            *(s32**)scratch = spSave;
            scratch = (s32*)((u32)scratch - 4);
            __asm__ volatile("" : "+r"(scratch));
            spSave = scratch;
        }

        if (object->unk10C == 0) {
            do {
                func_80010000();
                func_8001DAAC();

                if (D_8007754C == 6) {
                    if ((D_8007C788[0].unk4 != 0) ||
                        (D_8007C788[0].unk0 & 0x2000)) {
                        object->unk110 = one;
                    }
                    if ((D_8007754C == 6) && (object->unk308 != 0)) {
                        object->unk110 = one;
                    }
                }

                if ((D_8007754C == 5) && (D_8007C788[0].unk4 & 0x2000)) {
                    object->unk110 = one;
                }

                if (object->unk3C <= 0) {
                    object->unk3C = 0x3C;
                    object->unk50 = minusOne;
                    object->unk4 = 0x29;
                    object->unk110 = one;
                    object->unk48 = 0;
                }

                if (object->unk110 != 0) {
                    if (object->unk114 == 0) {
                        object->unk114 = one;
                        object->unk30 = minusOne;
                    } else if (object->unk30 == 0) {
                        object->unk10C = one;
                    }
                }

                func_8001F010();
                D_8007797C = 0;
                D_80077800 = 0;
                D_80077818 = 0;
                D_8007783C = 0;
                D_8007784C = 0;
                D_80077B18 = 0;

                D_80077958 = func_80055194();
                func_8001EB58();
                D_80077958 = func_800551B8(D_80077958);
                D_800777B4 = func_80055194();
                func_80025DF4();
                D_800777B4 = func_800551B8(D_800777B4);
                D_800779B4 = func_80055194();
                func_80026340();
                D_800779B4 = func_800551B8(D_800779B4);
                D_8007788C = func_80055194();
                func_8001BBC8();
                D_8007788C = func_800551B8(D_8007788C);
                D_8007785C = func_80055194();
                func_8001F69C();
                D_8007785C = func_800551B8(D_8007785C);
                D_80077B94 = func_80055194();
                func_80050628();
                D_80077B94 = func_800551B8(D_80077B94);
                D_800779B0 = func_80055194();
                func_8001DF7C(0);
                func_8001DF7C(1);
                D_800779B0 = func_800551B8(D_800779B0);
                func_80016128();
                D_8007787C = func_80055194();
                func_8001F160();
                D_8007787C = func_800551B8(D_8007787C);
                func_80011B24();

                if (object->unk308 == 0) {
                    D_80077BB0 = func_80055194();
                    func_80027790();
                }
                func_8002733C();
                if (object->unk308 == 0) {
                    D_80077BB0 = func_800551B8(D_80077BB0);
                }

                func_800120A4();
                if (object->unk32C & 4) {
                    func_80019DAC(D_8007747C);
                }

                if (object->unk308 == 0) {
                    D_80077A84 = func_80055194();
                    func_80020BA4();
                    D_80077A84 = func_800551B8(D_80077A84);
                }

                func_80025CE8();
                D_80077B7C = ((F576C4)VSync)(1) - D_800779E4;
                D_80077B9C = func_80055194();
                DrawSync(0);
                D_80077B9C = func_800551B8(D_80077B9C);
                D_80077484 = one;
                D_80077978 = D_80077948;
                D_800779A8 = &D_800779A4[0][0x3FF];
                ((F576C4)VSync)(2);
                D_800779E4 = ((F576C4)VSync)(1);
            } while (object->unk10C == 0);
        }

        {
            s32 flag = D_8007754C;

            if ((flag != 0) && (object->unk34 != 0x29)) {
                if (flag & 4) {
                    object->unk48 = 0;
                    object->unk50 = minusOne;
                    object->unkC8 |= 0x2000;
                }
                func_8001D8D0();
            }
        }

        func_8001DA00();
        func_8004EC68();
        func_8001D490();
        spSave = (s32*)((u32)spSave + 4);
        spSave = *(s32**)spSave;
        func_800279E8();

        if (object->unk48 == one) {
            object->unkC = 4;
            object->unk48 = 0;
            object->unk4 = 0x2B;
            object->unk50 = 0;
        }

        if (object->unk48 == 2) {
            s32 countdown;
            register s32 nextState asm("v0");

            countdown = object->unk100;
            object->unk48 = 0;
            object->unk54 = countdown;

            if (countdown >= 0x64) {
                object->unk54 = 0x63;
            } else if (countdown < 0) {
                object->unk54 = 0;
            }

            if (object->unk3F8 != 0) {
                result = ((object->unk3F8 * 0x64) / object->unk3FC) + 2;
                object->unk58 = result;
                if (result >= 0x64) {
                    object->unk58 = 0x63;
                }
            } else {
                object->unk58 = 0;
            }

            if (object->unk34 == 0x18) {
                func_8005706C(0);
                func_8005706C(6);
                D_80077484 = 0;
                D_80077978 = 0;
                D_800779A8 = 0;
                object->unk4 = 0xF;
                func_80015224();
                object->unkC = 4;
                __asm__ volatile("" ::: "memory");
                object->unk50 = minusOne;
                object->unk8 = 0;
                nextState = 0x29;
                __asm__ volatile("" : "+r"(nextState));
                object->unk18 = one;
            } else {
                register s32 flag asm("v0");
                flag = object->unkC8 & 0x2000;
                if (!flag) {
                    nextState = 0x2C;
                } else {
                    nextState = 0x29;
                }
            }
            object->unk4 = nextState;
        }

        if (object->unk40 > 0) {
            continue;
        }

        object->unk40 = 0x384;

        two = 2;
        if (D_80077480 == two) {
            object->unk4 = one;
            D_80077480 = one;
            continue;
        }

        object->unk4 = two;
        D_80077480 = two;
        continue;
    }
}
