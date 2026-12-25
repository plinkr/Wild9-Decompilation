// SPDX-License-Identifier: AGPL-3.0-or-later
// LIBCD ISO9660.OBJ.
// Ported from eternal-silver-sssc-decomp decomp/SLUS_006.28/src/libcd_iso9660.c
// (MIT, (c) 2026 Bash Alarmist). _cmp, the data and the names of the static
// functions: Ported from psy-q-decomp src/cd/iso9660.c (MIT, (c) 2024 the
// psy-q-decomp contributors). Both derive from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

static s32 _cmp(char* a, char* b);
static s32 CD_newmedia(void);
static s32 CD_searchdir(s32 parent, char* name);
static s32 CD_cachefile(s32 dir);
static s32 cd_read(s32 sectors, s32 lba, u8* buf);

// The directory s_CdFiles holds, and CD_nopen when s_CdDirs was read.
static s32 s_CdCurrentDir = 0;
static s32 s_CdPreNopen = -1;

static CdlFILE s_CdFiles[CdlMAXFILE];
static CdlDIR s_CdDirs[CdlMAXDIR];
static IsoSector s_CdLoadBuf;

//! @bug The length of each part of the path is not checked against buf. The
//! names of the game are shorter.
CdlFILE* CdSearchFile(CdlFILE* fp, char* name) {
    char buf[32];
    s32 dir;
    s32 i;
    char* namePtr;
    char* bufPtr;

    if (s_CdPreNopen != CD_nopen) {
        if (!CD_newmedia()) {
            return NULL;
        }
        s_CdPreNopen = CD_nopen;
    }
    if (name[0] != '\\') {
        return NULL;
    }
    buf[0] = '\0';
    dir = 1;
    namePtr = name;
    for (i = 0; i < CdlMAXLEVEL; i++) {
        bufPtr = buf;
        while (*namePtr != '\\') {
            if (*namePtr == '\0') {
                goto out;
            }
            *bufPtr++ = *namePtr++;
        }
        if (*namePtr == '\0') {
            goto out;
        }
        namePtr++;
        *bufPtr = '\0';
        dir = CD_searchdir(dir, buf);
        if (dir == -1) {
            buf[0] = '\0';
            break;
        }
    }
out:
    if (i >= CdlMAXLEVEL) {
        if (CD_debug > 0) {
            printf("%s: path level (%d) error\n", name, i);
        }
        return NULL;
    }
    if (buf[0] == '\0') {
        if (CD_debug > 0) {
            printf("%s: dir was not found\n", name);
        }
        return NULL;
    }
    *bufPtr = '\0';
    //! @bug CD_cachefile returns -1 when the read fails, never 0, so the error
    //! is not seen and the search goes on in the directory read before. The
    //! game only uses the root, so it needs a failed read after the lid was
    //! opened.
    if (!CD_cachefile(dir)) {
        if (CD_debug > 0) {
            printf("CdSearchFile: disc error\n");
        }
        return NULL;
    }
    if (CD_debug > 1) {
        printf("CdSearchFile: searching %s...\n", buf);
    }
    for (i = 0; i < CdlMAXFILE; i++) {
        if (s_CdFiles[i].name[0] == '\0') {
            break;
        }
        if (_cmp(s_CdFiles[i].name, buf)) {
            if (CD_debug > 1) {
                printf("%s:  found\n", buf);
            }
            *fp = s_CdFiles[i];
            return &s_CdFiles[i];
        }
    }
    if (CD_debug > 0) {
        printf("%s: not found\n", buf);
    }
    return NULL;
}

static s32 _cmp(char* a, char* b) { return strncmp(a, b, 12) == 0; }

static s32 CD_newmedia(void) {
    CdlLBA lba;
    u8* p;
    IsoPathRecord* rec;
    s32 i;

    if (cd_read(1, 0x10, s_CdLoadBuf.data) != 1) {
        if (CD_debug > 0) {
            printf("CD_newmedia: Read error in cd_read(PVD)\n");
        }
        return 0;
    }
    if (strncmp(s_CdLoadBuf.pvd.id, "CD001", 5) != 0) {
        if (CD_debug > 0) {
            printf("CD_newmedia: Disc format error in cd_read(PVD)\n");
        }
        return 0;
    }

    // Upstream's form: pre970318 keeps `lba` in memory for it. `lba.i` does not
    // match.
    (&lba)->i = s_CdLoadBuf.pvd.pathTable;
    if (cd_read(1, lba.addr, s_CdLoadBuf.data) != 1) {
        if (CD_debug > 0) {
            printf("CD_newmedia: Read error (PT:%08x)\n", lba.addr);
        }
        return 0;
    }

    p = s_CdLoadBuf.data;
    if (CD_debug > 1) {
        printf("CD_newmedia: sarching dir..\n");
    }
    i = 0;
    while (p < s_CdLoadBuf.data + sizeof(s_CdLoadBuf)) {
        rec = (IsoPathRecord*)p;
        if (rec->nameLen == 0) {
            break;
        }
        s_CdDirs[i].lba.i = rec->lba;
        s_CdDirs[i].parent = rec->parent;
        s_CdDirs[i].number = i + 1;
        memcpy(s_CdDirs[i].name, rec->name, rec->nameLen);
        s_CdDirs[i].name[rec->nameLen] = '\0';
        p += 8 + rec->nameLen + rec->nameLen % 2;
        if (CD_debug > 1) {
            printf("\t%08x,%04x,%04x,%s\n", s_CdDirs[i].lba.addr,
                   s_CdDirs[i].number, s_CdDirs[i].parent, s_CdDirs[i].name);
        }
        if (++i >= CdlMAXDIR) {
            break;
        }
    }
    if (i < CdlMAXDIR) {
        s_CdDirs[i].parent = 0;
    }

    s_CdCurrentDir = 0;
    if (CD_debug > 1) {
        printf("CD_newmedia: %d dir entries found\n", i);
    }
    return 1;
}

static s32 CD_searchdir(s32 parent, char* name) {
    s32 i;

    for (i = 0; i < CdlMAXDIR; i++) {
        if (s_CdDirs[i].parent == 0) {
            return -1;
        }
        if ((s_CdDirs[i].parent == parent) &&
            (strcmp(name, s_CdDirs[i].name) == 0)) {
            return i + 1;
        }
    }
    return -1;
}

// The object has the copies of constant size inline, hence __builtin_memcpy:
// the SDK is built here with -fno-builtin.
static s32 CD_cachefile(s32 dir) {
    CdlLBA lba;
    IsoDirRecord* rec;
    s32 i;

    if (dir == s_CdCurrentDir) {
        return 1;
    }
    // s_CdDirs[dir - 1] does not match.
    if (cd_read(1, (s_CdDirs - 1)[dir].lba.addr, s_CdLoadBuf.data) != 1) {
        if (CD_debug > 0) {
            printf("CD_cachefile: dir not found\n");
        }
        return -1;
    }
    if (CD_debug > 1) {
        printf("CD_cachefile: searching...\n");
    }
    i = 0;
    rec = (IsoDirRecord*)s_CdLoadBuf.data;
    while ((u8*)rec < s_CdLoadBuf.data + sizeof(s_CdLoadBuf)) {
        if (rec->len == 0) {
            break;
        }
        lba.i = rec->lba;
        CdIntToPos(lba.addr, &s_CdFiles[i].pos);
        __builtin_memcpy(&s_CdFiles[i].size, &rec->size, 4);
        switch (i) {
        case 0:
            __builtin_memcpy(s_CdFiles[0].name, ".", 2);
            break;
        case 1:
            __builtin_memcpy(s_CdFiles[1].name, "..", 3);
            break;
        default:
            memcpy(s_CdFiles[i].name, rec->name, rec->nameLen);
            s_CdFiles[i].name[rec->nameLen] = '\0';
            break;
        }
        if (CD_debug > 1) {
            printf("\t(%02x:%02x:%02x) %8d %s\n", s_CdFiles[i].pos.minute,
                   s_CdFiles[i].pos.second, s_CdFiles[i].pos.sector,
                   s_CdFiles[i].size, s_CdFiles[i].name);
        }
        rec = (IsoDirRecord*)((u8*)rec + rec->len);
        if (++i >= CdlMAXFILE) {
            break;
        }
    }
    s_CdCurrentDir = dir;
    if (i < CdlMAXFILE) {
        s_CdFiles[i].name[0] = '\0';
    }
    if (CD_debug > 1) {
        printf("CD_cachefile: %d files found\n", i);
    }
    return 1;
}

static s32 cd_read(s32 sectors, s32 lba, u8* buf) {
    CdlLOC pos;

    CdIntToPos(lba, &pos);
    CdControl(CdlSetloc, (u8*)&pos, NULL);
    CdRead(sectors, (u32*)buf, CdlModeSpeed);
    return CdReadSync(0, NULL) == 0;
}
