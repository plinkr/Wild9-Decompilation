// SPDX-License-Identifier: AGPL-3.0-or-later

#include "decomp.h"
#include "functions.h"
#include "globals.h"
#include "rng.h"
#include "actor.h"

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
    s32 n;
    s16 angle;

    self = ctx->unk44;
    data = self->data;
    slot = data->unk160[0];
    if (data->unk160[2] == 0) {
        if (slot < 0 || D_80077848[slot] == 0 || D_80077848[slot] == 2) {
            slot = func_80042A70();
        }
        if (slot >= 0) {
            D_80077848[slot] = 2;
            data->pathState.x = D_8007792C[slot].vx << 12;
            data->pathState.y = D_8007792C[slot].vy << 12;
            data->pathState.z = D_8007792C[slot].vz << 12;
            data->props.rot[0].angle = 0;
            angle = -D_80077808;
            data->props.rot[1].angle = D_80077AC0[slot] + angle;
            if (D_80077A44 != &D_8006F8B4) {
                data->props.rot[2].angle =
                    (D_80077A0C[slot] == 2 || D_80077A0C[slot] == 3)
                        ? D_80077B5C[slot]
                        : 0;
            }
            data->flags.half[0] &= ~4;
            data->props.flags |= 0x40;
            if (D_80077A44->unk18 == 1) {
                v = D_80077A0C[slot];
                if (v < 2) {
                    if (slot == D_80077910 && D_80077A94 >= 6) {
                        anim = 0;
                        data->props.rot[1].angle = 0;
                    } else if (data->pathState.z > 0xFA0000) {
                        anim = D_80077A0C[slot] * 3 + 1;
                    } else {
                        anim = D_80077A0C[slot] * 3 + 2;
                    }
                } else if (v == 4) {
                    anim = 10;
                } else {
                    anim = v + 5;
                }
                if (data->unk160[1] != anim) {
                    func_8003C174(self, anim, data->unk160[1]);
                    data->unk160[1] = anim;
                }
                if (anim == 10) {
                    func_8003C174(self, 11, -1);
                } else {
                    func_8003C174(self, -1, 11);
                }
            } else if (D_80077A44 == &D_8006F8B4) {
                func_8003C13C(self);
                if (data->pathState.z > 0x1838000) {
                    func_8003C174(self, -1, 2);
                }
                if (D_80077A0C[slot] >= 2) {
                    func_8003C174(self, -1, 0);
                    func_8003C174(self, -1, 3);
                    if (D_80077A0C[slot] == 5) {
                        func_8003C174(self, -1, 1);
                    }
                } else if ((RngNext() & 0xFFF) >= 0xFFB) {
                    D_80077A0C[slot] = 5;
                    func_8003DCC0(self);
                    D_80077B5C[slot] = D_80077AFC[slot].vy;
                    spawn = ActorCreate(0xE, 0);
                    spawnData = spawn->data;
                    spawnData->unk160[1] = -1;
                    spawnData->unk160[2] = 2;
                    spawnData->flags.half[0] |= 0x100;
                    spawnData->unk160[0] = slot;
                    spawnData->unk160[3] = 0x1E;
                    spawnData->props.flags &= ~0x80;
                    spawnData->pathState.x = D_8007792C[slot].vx << 12;
                    spawnData->pathState.y = D_8007792C[slot].vy << 12;
                    spawnData->pathState.z = D_8007792C[slot].vz << 12;
                    spawnData->props.rot[1].angle =
                        D_80077AC0[slot] - D_80077808;
                    spawnData->props.rot[2].angle = D_80077B5C[slot];
                    func_8003C104(spawn);
                    func_8003C174(spawn, 0, -1);
                }
            } else if (D_80077A44 == &D_8006FB84) {
                func_8003C104(self);
                if (slot == D_80077910 && D_80077A94 >= 6) {
                    func_8003C174(self, 6, -1);
                } else if (data->pathState.z > 0x1838000) {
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
                        if (data->pathState.z < 0x1838000) {
                            func_8003C174(self, 5, -1);
                        }
                        func_8003C174(self, 6, -1);
                    } else {
                        D_80077AFC[slot].vx -= 0x3C;
                        data->pathState.y -= 0xC8000;
                        D_80077B5C[slot] -= 0xC0;
                        func_8003C174(self, 7, -1);
                    }
                } else {
                    if (v < 2) {
                        y = data->pathState.z;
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
                        spawn = ActorCreate(0xE, 0);
                        spawnData = spawn->data;
                        spawnData->unk160[0] = slot;
                        spawnData->unk160[1] = -1;
                        if (D_80077A0C[slot] == 0x400) {
                            n = 1;
                        } else {
                            n = 2;
                        }
                        spawnData->flags.half[0] |= 0x100;
                        spawnData->unk160[2] = n;
                        spawnData->props.flags &= ~0x80;
                        spawnData->pathState.x = D_8007792C[slot].vx << 12;
                        spawnData->pathState.y = D_8007792C[slot].vy << 12;
                        spawnData->pathState.z = D_8007792C[slot].vz << 12;
                        spawnData->props.rot[1].angle =
                            D_80077AC0[slot] - D_80077808;
                        spawnData->props.rot[2].angle = D_80077B5C[slot];
                        if (D_80077A0C[slot] == 0x800) {
                            spawnData->props.rot[0].angle = 0;
                            D_80077B60[slot] =
                                (D_80077808 - D_80077AC0[slot] - 0x400) & 0xFFF;
                            spawnData->props.rot[1].angle =
                                (spawnData->props.rot[1].angle +
                                 D_80077B60[slot]) &
                                0xFFF;
                        }
                        func_8003C104(spawn);
                        if (spawnData->pathState.z > 0x1838000) {
                            func_8003C174(spawn, 0, -1);
                            func_8003C174(spawn, 1, -1);
                        } else if (spawnData->pathState.z <= -0x3E8000) {
                            func_8003C174(spawn, 3, -1);
                        } else {
                            func_8003C174(spawn, 2, -1);
                        }
                        D_80077A0C[slot] = 0x100;
                    }
                    if (data->pathState.z < 0xBB8000) {
                        func_8003C174(self, 4, -1);
                        func_8003C174(self, 5, -1);
                    }
                }
            }
        } else {
            data->flags.half[0] |= 4;
            data->props.flags &= ~0x40;
        }
        data->unk160[0] = slot;
        return;
    }
    if (D_80077924 >= 20) {
        data->flags.half[0] |= ENTITY_REMOVE;
    }
    func_8003C104(self);
    angle = -D_80077808;
    data->props.rot[1].angle = D_80077AC0[slot] + angle;
    data->pathState.x = D_8007792C[slot].vx << 12;
    data->pathState.y = D_8007792C[slot].vy << 12;
    data->pathState.z = D_8007792C[slot].vz << 12;
    data->props.rot[1].angle = (D_80077AC0[slot] + angle) & 0xFFF;
    if (D_80077A44 == &D_8006F8B4) {
        func_8003C174(self, 0, -1);
        if (data->unk160[3] == 0) {
            data->pathState.y = D_80077B5C[slot] << 12;
            if ((D_80077B5C[slot] -= 100) < -3000) {
                data->flags.half[0] |= ENTITY_REMOVE;
            }
        } else if (--data->unk160[3] == 0) {
            func_8004F5F4(0x57, 0xFFF, 0x40, 1);
        }
    } else if (D_80077A44 == &D_8006FB84) {
        data->props.rot[1].angle = 0;
        func_8003C174(self, 7, -1);
    } else if (D_80077A44 == &D_8006FA94) {
        data->props.rot[2].angle = D_80077B5C[slot];
        if (data->unk160[2] == 2) {
            data->props.rot[1].angle =
                (data->props.rot[1].angle + D_80077B60[slot]) & 0xFFF;
        }
        if (D_80077848[slot] == 0 || D_80077A0C[slot] != 0x100) {
            data->flags.half[0] |= ENTITY_REMOVE;
        }
        if (data->pathState.z > 0x1838000) {
            func_8003C174(self, 0, -1);
            func_8003C174(self, 1, -1);
        } else if (data->pathState.z <= -0x3E8000) {
            func_8003C174(self, 3, -1);
        } else {
            func_8003C174(self, 2, -1);
        }
        if (D_80077B5C[slot] < 0x400) {
            if (data->unk160[2] == 2) {
                D_80077B5C[slot] += 0x100;
            } else {
                D_80077B5C[slot] += 0x40;
            }
        } else if (D_80077B5C[slot] == 0x400) {
            y = data->pathState.z;
            if (y < 800) {
                t = (((-y + 800) >> 12) * 0x1FFF) >> 12;
            } else {
                t = 0;
            }
            func_8004F5F4(0x6E, t, 0x40, 1);
            D_80077B5C[slot] = 0x401;
        }
    }
}
