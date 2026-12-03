// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

// !FAKE: second name for D_80077798. The original reaches x through $gp and
// y, w and h with lui/%lo; with one name GCC reaches the fields through the
// address it loads for func_800211E0 instead.
extern RECT D_80077798_v asm("DAT_80077798");

// Loads one chunk of a level file; `data` points to the records after the
// chunk header.
void func_8001FD54(func_8001FD54_Chunk* chunk, void* data) {
    // The original reuses these across cases: VDAT keeps its size class in
    // `du` and the packed VRAM position in `i`, INST its node count in `j`.
    s32 i;
    s32 j;
    s32 du;

    switch (chunk->tag) {
    case 0x56444154: // VDAT
        // Read through `data`: a typed local here is copied to a register of
        // its own, which the ROM does not do.
        D_80077798_v.w = ((func_8001FD54_Vdat*)data)->w;
        D_80077798_v.h = ((func_8001FD54_Vdat*)data)->h;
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
            LoadImage(&D_80077798, ((func_8001FD54_Vdat*)data)->pixels);
            DrawSync(0);
        }
        break;
    case 0x46523244: { // FR2D
        func_80026B20_Sheet* sheet = data;

        sheet->unk8 = D_80077798;
        func_80026178(sheet);
        func_800262F8(sheet);
        break;
    }
    case 0x454E5432: // ENT2
        D_80077570 = func_80028934(data);
        D_80077574 = 0;
        break;
    case 0x4D455332: { // MES2
        s32 index;

        D_80077578 = data;
        D_800778C0++;
        if (D_80077578->unk4 != NULL) {
            D_80077578->unk4 += (s32)data;
        }
        func_8001F9D0(D_80077578);
        if (D_80077570 != NULL) {
            index = D_80077574;
            if (index >= 0) {
                if (index < 0x20) {
                    D_80077574 = index + 1;
                    D_80077570->meshes[index] = D_80077578;
                }
            }
        }
        break;
    }
    case 0x46414332: { // FAC2
        func_8001FD54_Face* face;
        func_8001FD54_Quad* quad;
        s32 v;
        u16 clut;
        u16 tpage;
        s32 mode;

        D_80077578->faces = data;
        face = data;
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
                quad = (func_8001FD54_Quad*)face;
                v = quad->u3 + du;
                if (v > 0xFF) {
                    v = 0xFF;
                }
                quad->u3 = v;
                v = quad->v3 + (u8)D_80077798_v.y;
                if (v > 0xFF) {
                    v = 0xFF;
                }
                quad->v3 = v;
                face = (func_8001FD54_Face*)(quad + 1);
            } else {
                face++;
            }
        }
        break;
    }
    case 0x4D524732: // MRG2
        D_80077578->mrg = data;
        break;
    case 0x4B585053: // KXPS
        if (D_80077570 != NULL) {
            func_8001FD54_Kxps** table = data;

            for (i = 0; i < chunk->count; i++, table++) {
                func_8001FD54_Kxps* obj;

                obj = *table = (func_8001FD54_Kxps*)((u8*)data + (s32)*table);
                for (j = 0; j < obj->count; j++) {
                    func_8001FD54_KxpsEntry* e = &obj->entries[j];

                    e->unk4 = (func_8002461C_Key*)((u8*)obj + (s32)e->unk4);
                    e->unk8 = (func_80025304_Arg*)((u8*)obj + (s32)e->unk8);
                    e->unkC = (func_80024FD0_Spot*)((u8*)obj + (s32)e->unkC);
                }
            }
            D_80077570->kxps = data;
            D_80077570->kxpsCount = chunk->count;
        }
        break;
    case 0x56435F41: // VC_A
        if (D_80077570 != NULL) {
            D_80077570->vca = data;
        }
        break;
    case 0x56434942: // VCIB
        if (D_80077570 != NULL) {
            D_80077570->vcib = data;
            D_80077570->vcibCount = chunk->count;
        }
        break;
    case 0x57524C44: // WRLD
        D_8007777C = D_800778C0;
        break;
    case 0x494E5354: { // INST
        D_80077968_Node* mesh;

        j = D_800778C0 - D_8007777C;
        D_80077960 = data;
        D_8007794C = chunk->count;
        mesh = func_8001FA00(D_8007777C);
        for (i = 0; i < j; i++) {
            D_8007ADA0[i] = mesh;
            mesh = mesh->next;
        }
        D_80077830 = 0;
        D_80077BF4 = 0;
        D_800777EC = 0;
        for (i = 0; i < D_8007794C; i++) {
            mesh = D_8007ADA0[D_80077960[i].mesh];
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
        // Turns the CPNT, CLNK, CCAM and CCMV indices into pointers.
        D_80077B1C = data;
        D_8007786C = chunk->count;
        for (i = 0; i < chunk->count; i++) {
            func_80019718_Anim* anim = D_80077B1C;

            anim->unk4 = &D_80077BC4[(s32)anim->unk4];
            anim->unk8 = &D_80077A40[(s32)anim->unk8];
            anim->unkC = &D_80077770[(s32)anim->unkC];
            for (j = 0; j < anim->unk0; j++) {
                anim->unkC[j].unk14 =
                    (func_80019718_KeyList*)(D_8007775C +
                                             (s32)anim->unkC[j].unk14);
            }
            D_80077B1C++;
        }
        D_80077B1C = data;
        break;
    case 0x54524947: { // TRIG
        D_8007768C_List* list = data;

        D_8007768C = list;
        list->unk4 = (D_8007768C_Node*)(list + 1);
        func_8004B558(list);
        break;
    }
    case 0x41545832: // ATX2
        func_80020A8C(data, &D_80077798);
        if (D_80077570 != NULL && D_80077574 >= 0) {
            func_80020A64(data, D_80077570);
        } else {
            func_80020A38(data);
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
