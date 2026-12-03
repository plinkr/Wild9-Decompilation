// SPDX-License-Identifier: AGPL-3.0-or-later

#include "decomp.h"
#include "functions.h"
#include "globals.h"

void func_80042AF8(ScriptCtx* ctx) {
    Entity* self;
    EntityData* data;
    Entity* spawn;
    EntityData* spawnData;
    s32 slot;
    s32 anim;
    s16 v;
    s32 y;
    s32 t;
    s16 u;
    s32 n;

    self = ctx->unk44;
    data = self->data;
    slot = data->unk160;
    if (data->unk168 == 0) {
        if (slot < 0 || D_80077848[slot] == 0 || D_80077848[slot] == 2) {
            slot = func_80042A70();
        }
        if (slot >= 0) {
            D_80077848[slot] = 2;
            data->unk2CC.unk20 = D_8007792C[slot].vx << 12;
            data->unk2CC.unk24 = D_8007792C[slot].vy << 12;
            data->unk2CC.unk28 = D_8007792C[slot].vz << 12;
            data->unk190.unkBE[0].unk2 = 0;
            // !FAKE: negated operand first; `a - b` loads D_80077808 too late.
            data->unk190.unkBE[1].unk2 = -D_80077808 + D_80077AC0[slot];
            if (D_80077A44 != &D_8006F8B4) {
                // !FAKE: goes through `u`; a ternary stores the zero directly.
                if (D_80077A0C[slot] == 2 || D_80077A0C[slot] == 3) {
                    u = D_80077B5C[slot];
                } else {
                    u = 0;
                }
                data->unk190.unkBE[2].unk2 = u;
            }
            data->unk4.half[0] &= ~4;
            data->unk190.unk0 |= 0x40;
            if (D_80077A44->unk18 == 1) {
                v = D_80077A0C[slot];
                if (v < 2) {
                    if (slot == D_80077910 && D_80077A94 >= 6) {
                        anim = 0;
                        data->unk190.unkBE[1].unk2 = 0;
                    } else if (data->unk2CC.unk28 > 0xFA0000) {
                        anim = D_80077A0C[slot] * 3 + 1;
                    } else {
                        anim = D_80077A0C[slot] * 3 + 2;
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
                if (data->unk2CC.unk28 > 0x1838000) {
                    func_8003C174(self, -1, 2);
                }
                if (D_80077A0C[slot] >= 2) {
                    func_8003C174(self, -1, 0);
                    func_8003C174(self, -1, 3);
                    if (D_80077A0C[slot] == 5) {
                        func_8003C174(self, -1, 1);
                    }
                } else if ((func_8001F7B4() & 0xFFF) >= 0xFFB) {
                    D_80077A0C[slot] = 5;
                    func_8003DCC0(self);
                    D_80077B5C[slot] = D_80077AFC[slot].vy;
                    spawn = func_80028B98(0xE, 0);
                    spawnData = spawn->data;
                    spawnData->unk164 = -1;
                    spawnData->unk168 = 2;
                    spawnData->unk4.half[0] |= 0x100;
                    spawnData->unk160 = slot;
                    spawnData->unk16C = 0x1E;
                    spawnData->unk190.unk0 &= ~0x80;
                    spawnData->unk2CC.unk20 = D_8007792C[slot].vx << 12;
                    spawnData->unk2CC.unk24 = D_8007792C[slot].vy << 12;
                    spawnData->unk2CC.unk28 = D_8007792C[slot].vz << 12;
                    spawnData->unk190.unkBE[1].unk2 =
                        D_80077AC0[slot] - D_80077808;
                    spawnData->unk190.unkBE[2].unk2 = D_80077B5C[slot];
                    func_8003C104(spawn);
                    func_8003C174(spawn, 0, -1);
                }
            } else if (D_80077A44 == &D_8006FB84) {
                func_8003C104(self);
                if (slot == D_80077910 && D_80077A94 >= 6) {
                    func_8003C174(self, 6, -1);
                } else if (data->unk2CC.unk28 > 0x1838000) {
                    if (D_80077A0C[slot] < 2) {
                        func_8003C174(self, 2, -1);
                        func_8003C174(self, 3, -1);
                    } else {
                        func_8003C174(self, 4, -1);
                        func_8003C174(self, 5, -1);
                    }
                } else if (D_80077A0C[slot] >= 2) {
                    func_8003C174(self, 1, -1);
                } else {
                    func_8003C174(self, 0, -1);
                }
            } else {
                func_8003C104(self);
                v = D_80077A0C[slot];
                if (v == 2 || v == 3) {
                    if (v & 1) {
                        if (data->unk2CC.unk28 < 0x1838000) {
                            func_8003C174(self, 5, -1);
                        }
                        func_8003C174(self, 6, -1);
                    } else {
                        D_80077AFC[slot].vx -= 0x3C;
                        data->unk2CC.unk24 -= 0xC8000;
                        D_80077B5C[slot] -= 0xC0;
                        func_8003C174(self, 7, -1);
                    }
                } else {
                    if (v < 2) {
                        y = data->unk2CC.unk28;
                        if (y > 0x1838000) {
                            func_8003C174(self, 0, -1);
                            func_8003C174(self, 1, -1);
                        } else if (y <= -0x3E8000) {
                            func_8003C174(self, 3, -1);
                        } else {
                            func_8003C174(self, 2, -1);
                        }
                    } else if (v != 0x100) {
                        D_80077B5C[slot] = 0;
                        spawn = func_80028B98(0xE, 0);
                        spawnData = spawn->data;
                        spawnData->unk160 = slot;
                        spawnData->unk164 = -1;
                        if (D_80077A0C[slot] == 0x400) {
                            n = 1;
                        } else {
                            n = 2;
                        }
                        spawnData->unk4.half[0] |= 0x100;
                        spawnData->unk168 = n;
                        spawnData->unk190.unk0 &= ~0x80;
                        spawnData->unk2CC.unk20 = D_8007792C[slot].vx << 12;
                        spawnData->unk2CC.unk24 = D_8007792C[slot].vy << 12;
                        spawnData->unk2CC.unk28 = D_8007792C[slot].vz << 12;
                        spawnData->unk190.unkBE[1].unk2 =
                            D_80077AC0[slot] - D_80077808;
                        spawnData->unk190.unkBE[2].unk2 = D_80077B5C[slot];
                        if (D_80077A0C[slot] == 0x800) {
                            spawnData->unk190.unkBE[0].unk2 = 0;
                            D_80077B60[slot] =
                                (D_80077808 - D_80077AC0[slot] - 0x400) & 0xFFF;
                            spawnData->unk190.unkBE[1].unk2 =
                                (spawnData->unk190.unkBE[1].unk2 +
                                 D_80077B60[slot]) &
                                0xFFF;
                        }
                        func_8003C104(spawn);
                        if (spawnData->unk2CC.unk28 > 0x1838000) {
                            func_8003C174(spawn, 0, -1);
                            func_8003C174(spawn, 1, -1);
                        } else if (spawnData->unk2CC.unk28 <= -0x3E8000) {
                            func_8003C174(spawn, 3, -1);
                        } else {
                            func_8003C174(spawn, 2, -1);
                        }
                        D_80077A0C[slot] = 0x100;
                    }
                    if (data->unk2CC.unk28 < 0xBB8000) {
                        func_8003C174(self, 4, -1);
                        func_8003C174(self, 5, -1);
                    }
                }
            }
        } else {
            data->unk4.half[0] |= 4;
            data->unk190.unk0 &= ~0x40;
        }
        data->unk160 = slot;
        return;
    }
    if (D_80077924 >= 20) {
        data->unk4.half[0] |= 0x10;
    }
    func_8003C104(self);
    // !FAKE: same operand order as above, for negu + addu.
    data->unk190.unkBE[1].unk2 = -D_80077808 + D_80077AC0[slot];
    data->unk2CC.unk20 = D_8007792C[slot].vx << 12;
    data->unk2CC.unk24 = D_8007792C[slot].vy << 12;
    data->unk2CC.unk28 = D_8007792C[slot].vz << 12;
    data->unk190.unkBE[1].unk2 = (-D_80077808 + D_80077AC0[slot]) & 0xFFF;
    if (D_80077A44 == &D_8006F8B4) {
        func_8003C174(self, 0, -1);
        if (data->unk16C == 0) {
            data->unk2CC.unk24 = D_80077B5C[slot] << 12;
            if ((D_80077B5C[slot] -= 100) < -3000) {
                data->unk4.half[0] |= 0x10;
            }
        } else if (--data->unk16C == 0) {
            func_8004F5F4(0x57, 0xFFF, 0x40, 1);
        }
    } else if (D_80077A44 == &D_8006FB84) {
        data->unk190.unkBE[1].unk2 = 0;
        func_8003C174(self, 7, -1);
    } else if (D_80077A44 == &D_8006FA94) {
        data->unk190.unkBE[2].unk2 = D_80077B5C[slot];
        if (data->unk168 == 2) {
            data->unk190.unkBE[1].unk2 =
                (data->unk190.unkBE[1].unk2 + D_80077B60[slot]) & 0xFFF;
        }
        if (D_80077848[slot] == 0 || D_80077A0C[slot] != 0x100) {
            data->unk4.half[0] |= 0x10;
        }
        if (data->unk2CC.unk28 > 0x1838000) {
            func_8003C174(self, 0, -1);
            func_8003C174(self, 1, -1);
        } else if (data->unk2CC.unk28 <= -0x3E8000) {
            func_8003C174(self, 3, -1);
        } else {
            func_8003C174(self, 2, -1);
        }
        if (D_80077B5C[slot] < 0x400) {
            if (data->unk168 == 2) {
                D_80077B5C[slot] += 0x100;
            } else {
                D_80077B5C[slot] += 0x40;
            }
        } else if (D_80077B5C[slot] == 0x400) {
            y = data->unk2CC.unk28;
            if (y < 800) {
                // !FAKE: separate negation, for negu + addiu.
                y = -y;
                t = (((y + 800) >> 12) * 0x1FFF) >> 12;
            } else {
                t = 0;
            }
            func_8004F5F4(0x6E, t, 0x40, 1);
            D_80077B5C[slot] = 0x401;
        }
    }
}
