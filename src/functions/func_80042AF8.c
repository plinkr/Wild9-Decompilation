// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;
    s32 pad;
} func_80042AF8_Pos;

typedef struct {
    u8 unk0[4];
    u16 flags;
    u8 unk6[0x15A];
    s32 unk160;
    s32 unk164;
    s32 unk168;
    s32 unk16C;
    u8 unk170[0x20];
    s32 unk190;
    u8 unk194[0xBC];
    s16 unk250;
    u8 unk252[0xC];
    u16 unk25E;
    u8 unk260[0xC];
    u16 unk26C;
    u8 unk26E[0x7E];
    s32 unk2EC;
    s32 unk2F0;
    s32 unk2F4;
} func_80042AF8_Obj;

void func_80042AF8(void* arg0) {
    void* self;
    func_80042AF8_Obj* data;
    void* spawn;
    func_80042AF8_Obj* spawnData;
    s32 slot;
    s32 anim;
    s16 v;
    s32 y;
    s32 t;
    u16 u;
    s32 n;

    self = M2C_FIELD(arg0, void**, 0x44);
    data = M2C_FIELD(self, func_80042AF8_Obj**, 0x10);
    slot = data->unk160;
    if (data->unk168 == 0) {
        if (slot < 0 || ((s16*)D_80077848)[slot] == 0 ||
            ((s16*)D_80077848)[slot] == 2) {
            slot = func_80042A70();
        }
        if (slot >= 0) {
            ((s16*)D_80077848)[slot] = 2;
            data->unk2EC = ((func_80042AF8_Pos*)D_8007792C)[slot].x << 12;
            data->unk2F0 = ((func_80042AF8_Pos*)D_8007792C)[slot].y << 12;
            data->unk2F4 = ((func_80042AF8_Pos*)D_8007792C)[slot].z << 12;
            data->unk250 = 0;
            // !FAKE: negated operand first; `a - b` loads D_80077808 too late.
            data->unk25E = -D_80077808 + ((u16*)D_80077AC0)[slot];
            if (D_80077A44 != &D_8006F8B4) {
                // !FAKE: goes through `u`; a ternary stores the zero directly.
                if (((s16*)D_80077A0C)[slot] == 2 ||
                    ((s16*)D_80077A0C)[slot] == 3) {
                    u = ((u16*)D_80077B5C)[slot];
                } else {
                    u = 0;
                }
                data->unk26C = u;
            }
            data->flags &= ~4;
            data->unk190 |= 0x40;
            if (M2C_FIELD(D_80077A44, s32*, 0x18) == 1) {
                v = ((s16*)D_80077A0C)[slot];
                if (v < 2) {
                    if (slot == D_80077910 && D_80077A94 >= 6) {
                        anim = 0;
                        data->unk25E = 0;
                    } else if (data->unk2F4 > 0xFA0000) {
                        anim = ((s16*)D_80077A0C)[slot] * 3 + 1;
                    } else {
                        anim = ((s16*)D_80077A0C)[slot] * 3 + 2;
                    }
                } else if (v == 4) {
                    anim = 10;
                } else {
                    anim = v + 5;
                }
                if (data->unk164 != anim) {
                    func_8003C174(self, anim, data->unk164);
                    data->unk164 = anim;
                }
                if (anim == 10) {
                    func_8003C174(self, 11, -1);
                } else {
                    func_8003C174(self, -1, 11);
                }
            } else if (D_80077A44 == &D_8006F8B4) {
                func_8003C13C(self);
                if (data->unk2F4 > 0x1838000) {
                    func_8003C174(self, -1, 2);
                }
                if (((s16*)D_80077A0C)[slot] >= 2) {
                    func_8003C174(self, -1, 0);
                    func_8003C174(self, -1, 3);
                    if (((s16*)D_80077A0C)[slot] == 5) {
                        func_8003C174(self, -1, 1);
                    }
                } else if ((func_8001F7B4() & 0xFFF) >= 0xFFB) {
                    ((s16*)D_80077A0C)[slot] = 5;
                    func_8003DCC0(self);
                    ((u16*)D_80077B5C)[slot] =
                        M2C_FIELD(D_80077AFC + slot * 16, u16*, 4);
                    spawn = func_80028B98(0xE, 0);
                    spawnData = M2C_FIELD(spawn, func_80042AF8_Obj**, 0x10);
                    spawnData->unk164 = -1;
                    spawnData->unk168 = 2;
                    spawnData->flags |= 0x100;
                    spawnData->unk160 = slot;
                    spawnData->unk16C = 0x1E;
                    spawnData->unk190 &= ~0x80;
                    spawnData->unk2EC =
                        ((func_80042AF8_Pos*)D_8007792C)[slot].x << 12;
                    spawnData->unk2F0 =
                        ((func_80042AF8_Pos*)D_8007792C)[slot].y << 12;
                    spawnData->unk2F4 =
                        ((func_80042AF8_Pos*)D_8007792C)[slot].z << 12;
                    spawnData->unk25E = ((u16*)D_80077AC0)[slot] - D_80077808;
                    spawnData->unk26C = ((u16*)D_80077B5C)[slot];
                    func_8003C104(spawn);
                    func_8003C174(spawn, 0, -1);
                }
            } else if (D_80077A44 == &D_8006FB84) {
                func_8003C104(self);
                if (slot == D_80077910 && D_80077A94 >= 6) {
                    func_8003C174(self, 6, -1);
                } else if (data->unk2F4 > 0x1838000) {
                    if (((s16*)D_80077A0C)[slot] < 2) {
                        func_8003C174(self, 2, -1);
                        func_8003C174(self, 3, -1);
                    } else {
                        func_8003C174(self, 4, -1);
                        func_8003C174(self, 5, -1);
                    }
                } else if (((s16*)D_80077A0C)[slot] >= 2) {
                    func_8003C174(self, 1, -1);
                } else {
                    func_8003C174(self, 0, -1);
                }
            } else {
                func_8003C104(self);
                v = ((s16*)D_80077A0C)[slot];
                if (v == 2 || v == 3) {
                    if (v & 1) {
                        if (data->unk2F4 < 0x1838000) {
                            func_8003C174(self, 5, -1);
                        }
                        func_8003C174(self, 6, -1);
                    } else {
                        *(s32*)(D_80077AFC + slot * 16) -= 0x3C;
                        data->unk2F0 -= 0xC8000;
                        ((u16*)D_80077B5C)[slot] -= 0xC0;
                        func_8003C174(self, 7, -1);
                    }
                } else {
                    if (v < 2) {
                        y = data->unk2F4;
                        if (y > 0x1838000) {
                            func_8003C174(self, 0, -1);
                            func_8003C174(self, 1, -1);
                        } else if (y <= -0x3E8000) {
                            func_8003C174(self, 3, -1);
                        } else {
                            func_8003C174(self, 2, -1);
                        }
                    } else if (v != 0x100) {
                        ((s16*)D_80077B5C)[slot] = 0;
                        spawn = func_80028B98(0xE, 0);
                        spawnData = M2C_FIELD(spawn, func_80042AF8_Obj**, 0x10);
                        spawnData->unk160 = slot;
                        spawnData->unk164 = -1;
                        if (((s16*)D_80077A0C)[slot] == 0x400) {
                            n = 1;
                        } else {
                            n = 2;
                        }
                        spawnData->flags |= 0x100;
                        spawnData->unk168 = n;
                        spawnData->unk190 &= ~0x80;
                        spawnData->unk2EC =
                            ((func_80042AF8_Pos*)D_8007792C)[slot].x << 12;
                        spawnData->unk2F0 =
                            ((func_80042AF8_Pos*)D_8007792C)[slot].y << 12;
                        spawnData->unk2F4 =
                            ((func_80042AF8_Pos*)D_8007792C)[slot].z << 12;
                        spawnData->unk25E =
                            ((u16*)D_80077AC0)[slot] - D_80077808;
                        spawnData->unk26C = ((u16*)D_80077B5C)[slot];
                        if (((s16*)D_80077A0C)[slot] == 0x800) {
                            spawnData->unk250 = 0;
                            ((u16*)D_80077B60)[slot] =
                                (D_80077808 - ((u16*)D_80077AC0)[slot] -
                                 0x400) &
                                0xFFF;
                            spawnData->unk25E =
                                (spawnData->unk25E + ((u16*)D_80077B60)[slot]) &
                                0xFFF;
                        }
                        func_8003C104(spawn);
                        if (spawnData->unk2F4 > 0x1838000) {
                            func_8003C174(spawn, 0, -1);
                            func_8003C174(spawn, 1, -1);
                        } else if (spawnData->unk2F4 <= -0x3E8000) {
                            func_8003C174(spawn, 3, -1);
                        } else {
                            func_8003C174(spawn, 2, -1);
                        }
                        ((s16*)D_80077A0C)[slot] = 0x100;
                    }
                    if (data->unk2F4 < 0xBB8000) {
                        func_8003C174(self, 4, -1);
                        func_8003C174(self, 5, -1);
                    }
                }
            }
        } else {
            data->flags |= 4;
            data->unk190 &= ~0x40;
        }
        data->unk160 = slot;
        return;
    }
    if (D_80077924 >= 20) {
        data->flags |= 0x10;
    }
    func_8003C104(self);
    // !FAKE: same operand order as above, for negu + addu.
    data->unk25E = -D_80077808 + ((u16*)D_80077AC0)[slot];
    data->unk2EC = ((func_80042AF8_Pos*)D_8007792C)[slot].x << 12;
    data->unk2F0 = ((func_80042AF8_Pos*)D_8007792C)[slot].y << 12;
    data->unk2F4 = ((func_80042AF8_Pos*)D_8007792C)[slot].z << 12;
    data->unk25E = (-D_80077808 + ((u16*)D_80077AC0)[slot]) & 0xFFF;
    if (D_80077A44 == &D_8006F8B4) {
        func_8003C174(self, 0, -1);
        if (data->unk16C == 0) {
            data->unk2F0 = ((s16*)D_80077B5C)[slot] << 12;
            if ((((s16*)D_80077B5C)[slot] -= 100) < -3000) {
                data->flags |= 0x10;
            }
        } else if (--data->unk16C == 0) {
            func_8004F5F4(0x57, 0xFFF, 0x40, 1);
        }
    } else if (D_80077A44 == &D_8006FB84) {
        data->unk25E = 0;
        func_8003C174(self, 7, -1);
    } else if (D_80077A44 == &D_8006FA94) {
        data->unk26C = ((u16*)D_80077B5C)[slot];
        if (data->unk168 == 2) {
            data->unk25E = (data->unk25E + ((u16*)D_80077B60)[slot]) & 0xFFF;
        }
        if (((s16*)D_80077848)[slot] == 0 ||
            ((s16*)D_80077A0C)[slot] != 0x100) {
            data->flags |= 0x10;
        }
        if (data->unk2F4 > 0x1838000) {
            func_8003C174(self, 0, -1);
            func_8003C174(self, 1, -1);
        } else if (data->unk2F4 <= -0x3E8000) {
            func_8003C174(self, 3, -1);
        } else {
            func_8003C174(self, 2, -1);
        }
        if (((s16*)D_80077B5C)[slot] < 0x400) {
            if (data->unk168 == 2) {
                ((s16*)D_80077B5C)[slot] += 0x100;
            } else {
                ((s16*)D_80077B5C)[slot] += 0x40;
            }
        } else if (((s16*)D_80077B5C)[slot] == 0x400) {
            y = data->unk2F4;
            if (y < 800) {
                // !FAKE: separate negation, for negu + addiu.
                y = -y;
                t = (((y + 800) >> 12) * 0x1FFF) >> 12;
            } else {
                t = 0;
            }
            func_8004F5F4(0x6E, t, 0x40, 1);
            ((s16*)D_80077B5C)[slot] = 0x401;
        }
    }
}
