// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

// !FAKE: second name for D_80077798. The original reaches x through $gp but
// y, w and h with lui/%lo; maspsx here uses $gp for any offset of a $gp
// symbol, so the fields at a nonzero offset go through this alias.
extern RECT D_80077798_v asm("DAT_80077798");

typedef struct {
    u32 tag;
    u16 count;
} func_8001FD54_Chunk;

typedef struct {
    u8 unk0[8];
    D_80077968_Node* meshes[0x20];
    u8* kxps;
    s32 kxpsCount;
    u8* vca;
    s32 vcibCount;
    u8* vcib;
} func_8001FD54_Ent;

typedef struct {
    s32 unk0;
    u8* unk4;
    u8* unk8;
    u8* unkC;
} func_8001FD54_KxpsEntry;

typedef struct {
    u16 unk0;
    u16 count;
    func_8001FD54_KxpsEntry entries[1];
} func_8001FD54_Kxps;

typedef struct {
    D_80077968_Node* next;
    u8 unk4[6];
    u16 unkA;
    u8 unkC[2];
    u16 unkE;
    u8* faces;
    u8 unk14[4];
    u8* mrg;
} func_8001FD54_Mesh;

typedef struct {
    u8 unk0[0x12];
    s16 mesh;
    u8 unk14[0x10];
} func_8001FD54_Inst;

// A triangle is 0x20 bytes; a quad (flags bit 0) adds u3, v3: 0x28 bytes.
typedef struct {
    u8 unk0[6];
    u8 flags;
    u8 unk7;
    u8 u0;
    u8 v0;
    u16 clut;
    u8 unkC[8];
    u8 u1;
    u8 v1;
    u16 tpage;
    u8 unk18[6];
    u8 u2;
    u8 v2;
    u8 unk20[6];
    u8 u3;
    u8 v3;
} func_8001FD54_Face;

typedef struct {
    u16 count;
    s32 cpnt;
    s32 clnk;
    s32 ccam;
} func_8001FD54_Chdr;

typedef struct {
    u8 unk0[0x14];
    s32 ccmv;
} func_8001FD54_Ccam;

void func_8001FD54(func_8001FD54_Chunk* chunk, u8* data) {
    // The original reuses these across cases: VDAT keeps its size class in
    // `du` and the packed VRAM position in `i`, INST its node count in `j`.
    s32 i;
    s32 j;
    s32 du;

    switch (chunk->tag) {
    case 0x56444154: // VDAT
        D_80077798_v.w = ((u16*)data)[0];
        D_80077798_v.h = ((u16*)data)[2];
        du = 0;
        if (D_80077798_v.w <= 0x10) {
            du = 0x30;
        } else if (D_80077798_v.w <= 0x20) {
            du = 0x20;
        } else if (D_80077798_v.w <= 0x30) {
            du = 0x10;
        }
        if (D_80077798_v.w != 0 || D_80077798_v.h != 0) {
            i = func_800211E0(&D_80077798, du);
        } else {
            i = 0;
        }
        if (i == -1) {
            D_80077558++;
        }
        D_80077798_v.y = i >> 16;
        D_80077798.x = i;
        if (D_80077798_v.w != 0 || D_80077798_v.h != 0) {
            LoadImage(&D_80077798, (u32*)(data + 8));
            DrawSync(0);
        }
        break;
    case 0x46523244: // FR2D
        *(RECT*)(data + 8) = D_80077798;
        func_80026178(data);
        func_800262F8((s32*)data);
        break;
    case 0x454E5432: // ENT2
        D_80077570 = func_80028934(data);
        D_80077574 = 0;
        break;
    case 0x4D455332: { // MES2
        s32 index;

        D_80077578 = (D_80077968_Node*)data;
        D_800778C0++;
        if (((s32*)data)[1] != 0) {
            ((s32*)data)[1] += (s32)data;
        }
        func_8001F9D0(D_80077578);
        if (D_80077570 != 0) {
            index = D_80077574;
            if (index >= 0) {
                if (index < 0x20) {
                    D_80077574 = index + 1;
                    ((func_8001FD54_Ent*)D_80077570)->meshes[index] =
                        D_80077578;
                }
            }
        }
        break;
    }
    case 0x46414332: { // FAC2
        func_8001FD54_Face* face;
        s32 v;
        u16 clut;
        u16 tpage;
        s32 mode;

        ((func_8001FD54_Mesh*)D_80077578)->faces = data;
        face = (func_8001FD54_Face*)data;
        for (i = 0; i < chunk->count; i++) {
            du = (u16)D_80077798.x & 0x3F;
            if (du != 0) {
                mode = face->tpage & 3;
                if (mode != 0) {
                    if (mode == 1) {
                        du *= 2;
                    }
                } else {
                    du *= 4;
                }
                v = face->u0 + du;
                if (v > 0xFF) {
                    v = 0xFF;
                }
                face->u0 = v;
                v = face->u1 + du;
                if (v > 0xFF) {
                    v = 0xFF;
                }
                face->u1 = v;
                v = face->u2 + du;
                if (v > 0xFF) {
                    v = 0xFF;
                }
                face->u2 = v;
            }
            v = face->v0 + (u8)D_80077798_v.y;
            if (v > 0xFF) {
                v = 0xFF;
            }
            face->v0 = v;
            v = face->v1 + (u8)D_80077798_v.y;
            if (v > 0xFF) {
                v = 0xFF;
            }
            face->v1 = v;
            v = face->v2 + (u8)D_80077798_v.y;
            if (v > 0xFF) {
                v = 0xFF;
            }
            face->v2 = v;
            clut = face->clut;
            face->clut = GetClut(((clut & 0x7E00) >> 5) + D_80077798_v.x,
                                 (clut & 0x1FF) + D_80077798_v.y);
            tpage = face->tpage;
            face->tpage = GetTPage(tpage & 3, (tpage & 0xC) >> 2,
                                   ((tpage & 0x1E0) * 2) + D_80077798_v.x,
                                   ((tpage & 0x10) * 0x10) + D_80077798_v.y);
            if (face->flags & 1) {
                v = face->u3 + du;
                if (v > 0xFF) {
                    v = 0xFF;
                }
                face->u3 = v;
                v = face->v3 + (u8)D_80077798_v.y;
                if (v > 0xFF) {
                    v = 0xFF;
                }
                face->v3 = v;
                face = (func_8001FD54_Face*)((u8*)face + 0x28);
            } else {
                face = (func_8001FD54_Face*)((u8*)face + 0x20);
            }
        }
        break;
    }
    case 0x4D524732: // MRG2
        ((func_8001FD54_Mesh*)D_80077578)->mrg = data;
        break;
    case 0x4B585053: // KXPS
        if (D_80077570 != 0) {
            func_8001FD54_Kxps** table = (func_8001FD54_Kxps**)data;

            for (i = 0; i < chunk->count; i++, table++) {
                func_8001FD54_Kxps* obj;

                obj = *table = (func_8001FD54_Kxps*)(data + (s32)*table);
                for (j = 0; j < obj->count; j++) {
                    func_8001FD54_KxpsEntry* e = &obj->entries[j];

                    e->unk4 = (u8*)obj + (s32)e->unk4;
                    e->unk8 = (u8*)obj + (s32)e->unk8;
                    e->unkC = (u8*)obj + (s32)e->unkC;
                }
            }
            ((func_8001FD54_Ent*)D_80077570)->kxps = data;
            ((func_8001FD54_Ent*)D_80077570)->kxpsCount = chunk->count;
        }
        break;
    case 0x56435F41: // VC_A
        if (D_80077570 != 0) {
            ((func_8001FD54_Ent*)D_80077570)->vca = data;
        }
        break;
    case 0x56434942: // VCIB
        if (D_80077570 != 0) {
            ((func_8001FD54_Ent*)D_80077570)->vcib = data;
            ((func_8001FD54_Ent*)D_80077570)->vcibCount = chunk->count;
        }
        break;
    case 0x57524C44: // WRLD
        D_8007777C = D_800778C0;
        break;
    case 0x494E5354: { // INST
        func_8001FD54_Mesh* mesh;

        j = D_800778C0 - D_8007777C;
        D_80077960 = data;
        D_8007794C = chunk->count;
        mesh = (func_8001FD54_Mesh*)func_8001FA00(D_8007777C);
        for (i = 0; i < j; i++) {
            D_8007ADA0[i] = (D_80077968_Node*)mesh;
            mesh = (func_8001FD54_Mesh*)mesh->next;
        }
        D_80077830 = 0;
        D_80077BF4 = 0;
        D_800777EC = 0;
        for (i = 0; i < D_8007794C; i++) {
            mesh = (func_8001FD54_Mesh*)
                D_8007ADA0[((func_8001FD54_Inst*)D_80077960)[i].mesh];
            D_80077830 += mesh->unkA;
            D_800777EC += mesh->unkA - mesh->unkE;
            D_80077BF4 += mesh->unkE;
        }
        break;
    }
    case 0x49524742: // IRGB
        D_80077A24 = data;
        D_80077844 = chunk->count;
        func_8002096C();
        break;
    case 0x49524732: // IRG2
        D_80077A24 = data;
        D_80077844 = chunk->count;
        break;
    case 0x43504E54: // CPNT
        D_80077BC4 = data;
        D_80077814 = chunk->count;
        break;
    case 0x434C4E4B: // CLNK
        D_80077A40 = data;
        break;
    case 0x4343414D: // CCAM
        D_80077770 = data;
        break;
    case 0x43434D56: // CCMV
        D_8007775C = data;
        break;
    case 0x43484452: // CHDR
        D_80077B1C = (u16*)data;
        D_8007786C = chunk->count;
        for (i = 0; i < chunk->count; i++) {
            func_8001FD54_Chdr* chdr = (func_8001FD54_Chdr*)D_80077B1C;

            chdr->cpnt = (s32)(D_80077BC4 + (chdr->cpnt << 5));
            chdr->clnk = (s32)(D_80077A40 + (chdr->clnk << 3));
            chdr->ccam = (s32)(D_80077770 + chdr->ccam * 0x18);
            for (j = 0; j < chdr->count; j++) {
                func_8001FD54_Ccam* ccam =
                    (func_8001FD54_Ccam*)(j * 0x18 + chdr->ccam);

                ccam->ccmv = (s32)(D_8007775C + ccam->ccmv);
            }
            D_80077B1C += 8;
        }
        D_80077B1C = (u16*)data;
        break;
    case 0x54524947: // TRIG
        D_8007768C = data;
        M2C_FIELD(data, u8**, 4) = data + 0x18;
        func_8004B558(data);
        break;
    case 0x41545832: // ATX2
        func_80020A8C(data, &D_80077798);
        if (D_80077570 != 0 && D_80077574 >= 0) {
            func_80020A64((s32)data, (void*)D_80077570);
        } else {
            func_80020A38((s32)data);
        }
        break;
    case 0x534E4248: // SNBH
        if (D_80077ABC != 0) {
            func_8004F03C(0x8000, data);
        } else {
            func_8004F03C(0, data);
        }
        break;
    case 0x534E4244: // SNBD
        if (D_80077ABC != 0) {
            func_8004F260(0x8000, data);
        } else {
            func_8004F260(0, data);
            D_80077ABC = 1;
        }
        break;
    case 0x4D41544C: // MATL
    case 0x43414948: // CAIH
    case 0x46414345: // FACE
    case 0x53545247: // STRG
    case 0x4D524742: // MRGB
    case 0x4D455348: // MESH
    case 0x4E524D4C: // NRML
    case 0x544D4150: // TMAP
    case 0x56525458: // VRTX
        break;
    default:
        D_80077580++;
        break;
    }
}
