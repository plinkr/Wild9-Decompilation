// SPDX-License-Identifier: AGPL-3.0-or-later

// The camera module (src/game/camera.c): the camera object and its matrix,
// its quake, shake, sway and bob, the offsets the player steers, and the
// vector helpers (rotations, an approximate length, an arc tangent).

#ifndef WILD9_CAMERA_H
#define WILD9_CAMERA_H

#include "types.h"
#include "decomp.h"
#include "psyq/libgte.h"

// The camera tweak's offsets, which the CAMTWEAK functions of main fold into
// the camera keys: position ([1] y, [2] z) and angles ([0] x, [1] y).
extern s32 g_CamTweakOffset[3];
extern s32 g_CamTweakRot[3];

// `2` or `-2` by the sign of the last shake, counted towards 0 each frame.
extern s32 g_CameraShakeTimer;

// The quake shakes the camera while this is above 0; it falls by 10 a frame.
extern s32 g_QuakeStrength;

// The camera's matrix (the camera object's), which CameraUpdate builds every
// logic frame, and its data block.
extern MATRIX* g_CameraMatrix;
extern CameraEntityData* g_CameraData;

Entity* CameraCreate(void);
void CameraUpdate(Entity* camera);
void CameraQuakeTick(void);
void CameraSwayTick(void);
void CameraBobTick(void);
void CameraOffsetsUpdate(CameraEntityData* cam, Entity* player);
void CameraShakeRequest(s32* source, s32 amplitude, s32 rumble);
void CameraShakeTick(void);
void VectorRotateX(s32* vec, s16 angle);
void VectorRotateY(s32* vec, s16 angle);
void VectorRotateZ(s32* vec, s16 angle);
s32 ApproxDist2d(s32 a, s32 b);
s32 Atan2(s32 y, s32 x);

#endif
