// SPDX-License-Identifier: AGPL-3.0-or-later
// The music module (CdMusicDebugPrint to CdMusicVsyncTick): the level's CD
// audio track, played in report mode and polled once per VSync, started again
// when it ends, muted during the pause menu and stopped before a CD read.

#include "types.h"
#include "decomp.h"
#include "functions.h"
#include "globals.h"
#include "cd.h"
#include "music.h"
#include "text.h"
#include "psyq/libcd.h"
#include "psyq/libspu.h"

// s_CdMusicFlags, after the strings CdMusicDebugPrint shows for them.
#define CD_MUSIC_READY 0x1
#define CD_MUSIC_ERROR 0x2
#define CD_MUSIC_TIME 0x4
#define CD_MUSIC_LOOP 0x8
#define CD_MUSIC_MUTED 0x10
#define CD_MUSIC_USER_MUTE 0x20

// Track 1 holds the game's files.
#define CD_MUSIC_FIRST_TRACK 2

// The track the drive reports; -1 stopped, 0 to start g_CdMusicTrack.
static s32 s_CdMusicCurTrack = -1;
static s32 s_CdMusicMinute = 0;
static s32 s_CdMusicSecond = 0;
static s32 s_CdMusicFlags = 0;
// cd.c defines it too: both modules reach it through $gp, so both original
// files had this common.
s32 g_FileReadFlags;
s32 g_CdMusicTrack;
s32 g_CdMusicTrackCount;
// The lead-out, then one position per track, and the lead-out again after
// the last one; its size is the bss space up to the next common.
CdlLOC g_CdMusicToc[102];

// Prints the requested and the reported track, the reported time and the
// flags set since the last call, then clears them.
void CdMusicDebugPrint(void) {
    //! @bug The minute and second are the report's BCD bytes, printed as
    //! decimal numbers: 3:59 shows as 3:89.
    sprintf(g_PrintBuffer, "TRCK %ld CUR %ld %2ld:%2ld", g_CdMusicTrack,
            s_CdMusicCurTrack, s_CdMusicMinute, s_CdMusicSecond);
    TextPrint(g_PrintBuffer, 100, 20, 0);
    if (s_CdMusicFlags & CD_MUSIC_READY) {
        TextPrint("MUSIC READY", 100, 30, 0);
    }
    if (s_CdMusicFlags & CD_MUSIC_TIME) {
        TextPrint("MUSIC TIME", 100, 40, 0);
    }
    if (s_CdMusicFlags & CD_MUSIC_LOOP) {
        TextPrint("MUSIC LOOP", 100, 50, 0);
    }
    if (s_CdMusicFlags & CD_MUSIC_ERROR) {
        TextPrint("MUSIC ERROR", 100, 60, 0);
    }
    if (s_CdMusicFlags & CD_MUSIC_MUTED) {
        TextPrint("MUTED", 100, 70, 0);
    }
    if (s_CdMusicFlags & CD_MUSIC_USER_MUTE) {
        TextPrint("USERMUTE", 100, 80, 0);
    }
    s_CdMusicFlags = 0;
}

void CdMusicMute(void) {
    if (!(s_CdMusicFlags & CD_MUSIC_MUTED)) {
        CdControl(CdlMute, NULL, NULL);
        s_CdMusicFlags |= CD_MUSIC_MUTED;
    }
}

void CdMusicDemute(void) {
    // Nested: GCC folds an `&&` of the two tests into one compare of
    // (flags & 0x30) with 0x10, where the ROM tests each bit.
    if (!(s_CdMusicFlags & CD_MUSIC_USER_MUTE)) {
        if (s_CdMusicFlags & CD_MUSIC_MUTED) {
            CdControl(CdlDemute, NULL, NULL);
            s_CdMusicFlags &= ~CD_MUSIC_MUTED;
        }
    }
}

// Sends CdlMute even when the flags say the drive is muted.
static inline void CdMusicRemute(void) {
    s_CdMusicFlags &= ~CD_MUSIC_MUTED;
    CdMusicMute();
}

// Mutes the music until CdMusicUserDemute (the pause menu).
void CdMusicUserMute(void) {
    s_CdMusicFlags |= CD_MUSIC_USER_MUTE;
    CdMusicMute();
}

// CdMusicVsyncTick demutes on the drive's next report while it plays.
void CdMusicUserDemute(void) { s_CdMusicFlags &= ~CD_MUSIC_USER_MUTE; }

// Sends the CD audio to the SPU at g_ScriptGlobals.vars.musicVolume.
void CdMusicApplyVolume(void) {
    CdlATV vol;
    s32 volume;

    vol.val0 = 0xFF;
    vol.val1 = 0;
    vol.val2 = 0xFF;
    vol.val3 = 0;
    CdMix(&vol);
    SpuSetCommonCDMix(SPU_ON);
    volume = (g_ScriptGlobals.vars.musicVolume * 0x266600) >> 16;
    SpuSetCommonCDVolume(volume, volume);
}

void CdMusicStop(void) {
    u8 param;

    // Clearing the mute flags makes CdMusicMute send CdlMute again.
    s_CdMusicFlags &= ~(CD_MUSIC_MUTED | CD_MUSIC_USER_MUTE);
    CdMusicMute();
    s_CdMusicCurTrack = -1;
    param = 0;
    CdControl(CdlPause, &param, NULL);
}

// Plays track `track` (g_CdMusicTrack when negative) from the disc's table of
// contents, muted until CdMusicVsyncTick sees it play. During a file read the
// track only becomes g_CdMusicTrack, which CdMusicVsyncTick starts after it.
void CdMusicPlayTrack(s32 track) {
    u8 mode[4];

    if (g_FileReadFlags & FILE_READ_ACTIVE) {
        g_CdMusicTrack = track;
        s_CdMusicCurTrack = 0;
        return;
    }
    g_CdMusicTrackCount = CdGetToc(g_CdMusicToc);
    // The entry after a track is where it ends.
    g_CdMusicToc[g_CdMusicTrackCount + 1] = g_CdMusicToc[0];
    if (track < 0) {
        track = g_CdMusicTrack;
    }
    if (track < CD_MUSIC_FIRST_TRACK) {
        track = CD_MUSIC_FIRST_TRACK;
    }
    if (track > g_CdMusicTrackCount) {
        track = g_CdMusicTrackCount;
    }
    g_CdMusicTrack = track;
    s_CdMusicCurTrack = track;
    CdMusicRemute();
    CdControl(CdlNop, NULL, NULL);
    mode[0] = CdlModeDA | CdlModeRept;
    CdControl(CdlSetmode, mode, NULL);
    CdControl(CdlPlay, (u8*)&g_CdMusicToc[track], NULL);
    CdMusicApplyVolume();
}

// Once per VSync (VSyncSubmitFrame): reads the drive's report, starts the
// track again at its end or once the shell is closed after it was opened,
// and keeps the drive muted while stopped or reading a file.
void CdMusicVsyncTick(void) {
    u8 mode[4];
    u8 result[8];
    s32 intr;

    if (s_CdMusicCurTrack == -1 || (g_FileReadFlags & FILE_READ_ACTIVE)) {
        CdMusicMute();
        return;
    }
    if (s_CdMusicCurTrack == 0) {
        CdMusicPlayTrack(g_CdMusicTrack);
        return;
    }
    intr = CdReady(1, result);
    if (intr == CdlDataReady) {
        s_CdMusicFlags |= CD_MUSIC_READY;
        if (result[0] & CdlStatPlay) {
            CdMusicDemute();
        }
        // A report gives the time on the disc, or the time in the track
        // with bit 7 of its second set.
        if (!(result[4] & 0x80)) {
            s_CdMusicFlags |= CD_MUSIC_TIME;
            s_CdMusicCurTrack = btoi(result[1]);
            s_CdMusicMinute = result[3];
            s_CdMusicSecond = result[4];
            if (s_CdMusicMinute >= g_CdMusicToc[g_CdMusicTrack + 1].minute &&
                s_CdMusicSecond >= g_CdMusicToc[g_CdMusicTrack + 1].second) {
                s_CdMusicCurTrack = 0;
            }
        }
    } else if (intr == CdlDiskError) {
        if (result[0] & CdlStatShellOpen) {
            CdMusicMute();
            s_CdMusicFlags |= CD_MUSIC_ERROR;
        }
        return;
    }
    if ((s_CdMusicFlags & CD_MUSIC_ERROR) && CdControl(CdlNop, NULL, result) &&
        !(result[0] & CdlStatShellOpen)) {
        CdMusicRemute();
        s_CdMusicCurTrack = 0;
        CdMusicPlayTrack(g_CdMusicTrack);
        s_CdMusicFlags &= ~CD_MUSIC_ERROR;
        return;
    }
    // The drive went on into another track: play the requested one again.
    if (s_CdMusicCurTrack != g_CdMusicTrack &&
        !(s_CdMusicFlags & CD_MUSIC_ERROR)) {
        CdMusicRemute();
        mode[0] = CdlModeDA | CdlModeRept;
        s_CdMusicFlags |= CD_MUSIC_LOOP;
        CdControl(CdlSetmode, mode, NULL);
        CdControl(CdlPlay, (u8*)&g_CdMusicToc[g_CdMusicTrack], NULL);
        s_CdMusicCurTrack = g_CdMusicTrack;
    }
}
