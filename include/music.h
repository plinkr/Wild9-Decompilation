// SPDX-License-Identifier: AGPL-3.0-or-later

// The music module (src/game/music.c): the level's CD audio track, played
// with CdlPlay, polled once per VSync, muted during the pause menu and
// stopped before a CD read.

#ifndef WILD9_MUSIC_H
#define WILD9_MUSIC_H

#include "types.h"

void CdMusicDebugPrint(void);
void CdMusicMute(void);
void CdMusicDemute(void);
void CdMusicUserMute(void);
void CdMusicUserDemute(void);
void CdMusicApplyVolume(void);
void CdMusicStop(void);
void CdMusicPlayTrack(s32 track);
void CdMusicVsyncTick(void);

#endif
