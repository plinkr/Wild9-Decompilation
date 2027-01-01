# Bugs of the original game

The rebuild is byte exact, so it keeps every bug of Wild 9. In the C each one has a `//! @bug` comment, which gives the mechanism; this page says what follows from it in the game. The bugs of the scripts have no comment and are only here.

- **Seen** marks what was seen in an emulator with the USA disc. Everything else is read from the code, the scripts and the data of the discs, and says what would happen.
- An offset such as `HENRY 0x0991` is a class and a place in its `VC_A` on the USA disc ([SCRIPTS.md](SCRIPTS.md) says how to list it). The European disc has the same code at these places. The Japanese disc may have it at other offsets; where its code is known to differ, the entry says so.
- Levels are the indices of `s_LevelTable` (`src/game/level.c`): on foot 1, 2, 4, 7, 8, 10, 14 and 24 (Karn), hover bike 3, 6 and 13, beast 9, free fall 5 and 11.
- A name in capitals is an actor class. Wex is the player, the Rig is his weapon, whose beam grabs and holds actors, and an LGM is a little green man.

## What a player can meet

### The game stops

- **Left and Right held together.** Seen. The game hangs when both are held while Wex rides HENRY (level 7) or BEAST (level 8), or anywhere in level 24. The two walking states each test the other direction first and jump to it without a wait, so the thread never ends its turn, and `ScriptThreadRun` has no limit: `HENRY 0x0991` to `0x0A49`, `BEAST 0x1216` to `0x12A6`, `WEX 0x06CF` to `0x07BB` in the copy of level 24. It takes a digital pad that sends both directions at once, as a worn one or a keyboard in an emulator may. On foot in the other levels it does not happen, nor on the Japanese disc, where each state tests its own direction first.
- **More than 99 continues.** Seen, with the count written to memory. The results screen never ends: `HudCounterUpdate` stops at 99 and `ResultsScreenStep` waits for the counter to reach the count. A stage gives at most two continues, one for 99 gears and one for 99 torture, so the 100th takes at least 50 stages. Select and Start held for 60 frames go back to the main menu.
- **No free actor in a ride.** The game would freeze: `RideObstacleActorUpdate` uses the result of `ActorCreate` unchecked. Of the pool of 50, level 3 leaves 11 actors for rockets, missiles and pickups, and level 9 leaves 10 for grunts and fallen cacti. Neither the rockets nor the fallen cacti have a limit. It needs many at once, so it would be rare; in level 9 it takes the repeated actors of "The wrong cactus falls", below.
- **A movie whose stream stops.** The picture would stay and no button would do anything. `MovieDecodeVlc` waits `TIMEOUT` times for `TIMEOUT` polls, which is hours, and does not read the pad. It takes a stream that stops before the end of the movie, as when the lid is opened.

### Enemies, friends and pickups

- **A dropped LGM hits with the wrong strength.** Seen: the attack value, not the hit. When the Rig lets an LGM go and he stands up again, `LGM 0x1752` sets his attack from register 111. A thread has 15 registers, and 111 lands on his X, whose low half becomes the attack. Depending on where he lands, his touch would kill Wex, do nothing or give him health. The Japanese disc has the number 111 there.
- **Pokkit's pause code.** In level 4 the pause code that brings Pokkit to Wex would play its sound but not move him while his actor exists. `PauseCodeSpawnRescue` looks for him in list 5, and he is in `LIST_ALLY`.
- **Grunts that are shot spin too fast.** In level 4, when Pokkit or a SNIPER shoots them. `ScriptOpRegRandomReg` takes register 16, which is the thread's `pc`, an address, where the number 16 was meant: `GEARGUY 0x4D6D` and `0x4DF7`, `BIGYELLOWGRUNT 0x0E44` and `0x0EC1`, `GRUNTLGM 0x1058`. The turn speed they aim at would be any multiple of 16 that fits in 16 bits, not one from -128 to 128.
- **No more missiles in level 3.** If the actor pool is full when a pickup is due, `RidePickupUpdate` is not called again until the ride restarts, and no pickup would appear. Without missiles the enemy cannot be hurt.
- **The wrong cactus falls.** At the end of level 9 the thrown enemy would go through a cactus that stays up, and obstacle 0 would fall in its place, with a new actor for each frame of the contact (`RideEnemyContact`).
- **The enemy of the free falls.** In levels 5 and 11 the first one would come in along the middle of the tube, not at a random place (`FreefallEnemyReset`). Each would ignore a pickup in segment 0, one in 15 (`FreefallEnemyUpdate`), and be pushed by a fan 11 or 12 frames early (`FreefallObstacleUpdate`).

### Sound

- **Wex's hit sound goes silent.** Seen in level 2: one touch of a flame left the play count of `hit4` (658) at its limit of 3 with no voice playing it, and there it stayed. From then on the sound would be refused until another level loads. His scream takes the voice of the hit, and `SfxPlayVoice` does not give back the hit's count. It would be the same in levels 4, 8, 10 and 14.
- **The loops of a ride go silent.** Seen in levels 3 and 9. `SfxVoicesStop` does not give the play counts back when a ride restarts, so on the fourth attempt the loops are refused: the enemy's engine (3, 6 and 13), the wind and the enemy's saw (9), the wind of the tube (5 and 11).
- **A drip without its hum.** An LGMDRIP (levels 1 and 14) that is slammed twice with the Rig, left alive and met again after it went out of view would never start its hum: `LGMDRIP 0x0E03` waits for hit points that it no longer has.
- **A tick of the bomb is missing.** In the last second of NITRO's countdown (level 2) a `piston` (551) would be refused if a sound in a higher voice ends at that moment (`SfxPlayVoice`).
- **Three sounds do not fade.** `SfxVoiceKeyOn` takes the direction of the sustain from the wrong word, so they would stay at full level to their end: 484 `bionic` and 219 `bstprep` in level 8, 432 `bodyrip` in level 7.
- **One cry of two.** In level 9 Wex would always give `wxtrip1` when the beast trips or hits a cactus. `RideBeastTrip` and `RideBeastHitObstacle` test the whole random word, not its lowest bit.
- **Sounds of the rides stop early.** `RideDepthVolume` lacks a `FIXED`: the sounds of the enemy and of the cacti would go silent 5376 units ahead of the player and not 6176.

### Picture and vibration

- **The Rig's beam flashes.** Seen: the beam is updated twice in the frame after an LGM is grabbed, and not at all in one frame after he is let go. It would be about twice as bright in the first and missing in the second. `EntityListsRunScripts` reads the next entity after the scripts, and by then `ScriptOpSetList` has moved the actor to another list. In level 10, letting a GRUNTB or a GRUNTH go would make the platforms miss a frame too, and Wex, standing on one, would start to fall and land again.
- **The shape of the beam.** Aimed up, down or diagonally, its edges would be turned the wrong way: near the Rig when it is free, all along when it holds an actor (`BeamTrailStepAndEmit`). Each quad would get brighter away from the Rig and the next would start dimmer (`BeamTrailDraw`). While it holds an actor, the points near the Rig would lag behind (`BeamTrailPointRelease`).
- **The camera.** A shake from under 2000 units would be 17 % weaker than one from 2000 (`CameraUpdate`). In level 4 the camera would roll but not rise and fall (`CameraSwayTick`).
- **The fog is nearer than asked.** On foot it would run from about 13000 to 21300 units and not from 15000 to 24576, and it would be nearer in level 13 too (`SetFogNearFar`, of Sony's library).
- **The crash of level 13.** Wex would keep his pose instead of being thrown up, as the clip goes to another actor (`RidePlayerContact`). That actor would be invisible: it shows part 7 of a model whose parts end at 6.
- **Small effects of the rides.** The flame puffs of a damaged enemy would stay in place (`RideEnemyUpdate`). When level 13 is the first ride after power on, its first snowflakes would start too far away (`RideParticlesFill`).
- **Vibration.** An explosion of attack 111 at less than 1000 units from Wex would give 103 of 255 and not 85 (`NativeImpactEffect`). The small motor would start one vertical blank late every time (`PadStepCheck`, of Sony's library).

## Undecided

| Where | The bug | What is not known |
| --- | --- | --- |
| `ScriptOpSetEntity` | No case checks that the entity exists. `BIGYELLOWGRUNT 0x00A0` and `0x0107` (`0x0413` and `0x047A` in level 14) and `GRUNTLGM 0x006D` use the LGM they have just created, and `FINPT 0x00B3` the child created at `0x012D`, without a test | Whether the actor pool or the heap is ever full on foot. The RAM dumps of emulator sessions hold at most 22 actors of 60 in level 7 and 20 of 50 in the other levels on foot |
| `FINPT 0x00EA` | It removes the last entity that any script saved, not the finish point itself, if another script saves one before its next frame | Whether an actor that saves is alive while a friend leaves. The nearest spawn point of one is 12312 units away |
| `GRUNTF 0x1C17` | Touching a HAND that is not biting leaves the HAND as the target instead of Wex | Whether the two bodies meet in level 7 |
| `BIGYELLOWGRUNT 0x02DF`, `0x0652` in level 14 | Running from a bomb, he turns round at an edge with no wait: with an edge at less than 1800 units on both sides the game would hang | Whether the Rig can leave him in such a place. None starts in one |
| `HeapFree` | A block freed twice corrupts both lists | Whether Wex is ever culled after `ScriptOpRespawnAtCheckpoint`, which clears the flag that ties him to his spawn point. He would then be freed twice |
| `HeapAllocTop` | It skips a free block of the exact size | Whether the heap is ever so full that no other block serves |
| `EntityShadowsDraw` | With no memory for its packets it leaves `g_CameraMatrix` on a dead local | Whether the heap is ever that full |
| `SfxVoiceStart` | A held sound that has just expired gives its count back twice | Whether a loop stops and starts twice within its release, which only level 4 has the actors for |
| `Atan2` | It can read past its table and be 34 or 45 degrees off | Whether two distances ever fall in the narrow range that does it |

## It happens and nothing shows

| Where | The bug | Why nothing shows |
| --- | --- | --- |
| `s_ScriptOpcodes` | The size of eleven opcodes is wrong, so a skip can land inside an instruction | One skip does, `BLAST 0x0065`. The byte it runs is a search that fails |
| `ScriptOpIfTargetDistance` | With no target it tests the last distance measured | Of the 29 classes that use it, only the grunts hit by Pokkit can go on with a lost target, when he goes away, and they do as they did before |
| `ScriptOpStartOrEndThread` | The registers of the new thread are not cleared | Only LGMDRIP reads any before it is set: a voice, which `SfxVoiceUpdate` ignores unless it plays the same sound, and its last impact sound, where a wrong value only allows a repeat |
| `ScreenFeedbackPulseStart` | The phase is not reset | One frame, within the normal swing of the pulse |
| `ScriptOpMemoryCard` | It compares a word of the save that it has not read (`unk8`), and may write that garbage back | Nothing else reads the word |
| `CONTINUE09 0x1780` | A counter starts from register 50, a word past the 15 registers that holds 100, where the number 50 was meant | The camera looks at the actor for 60 frames, not 49 |
| `POKKIT 0x078A` | `pokkitAmmo` starts at 99 and nothing takes from it | His shots never run out |
| `CollisionTestLists` | The test that spares the actor held by the Rig is never true, and a new entity is not skipped as the second of a pair | Wex's script spares the held actor, and the new entity is touched one frame early |
| `NativePlaceAtPoint` | On a path it sets the height of the wrong actor | `EntityListsApplyMotion` places both again in the same frame |
| `LevelLoadingScreen` | The prompt "Press X to start" is never drawn | The level starts by itself |
| `SpawnPointsRestore`, `SpawnPointsUpdate` | They read a spawn point or an actor just freed, or the CRYSTAL of level 10 after she is gone | The memory still holds its values. Around where she was, or around the actor that takes her node, a few spawn points out of view stay active |
| `RideParticleUpdate`, `RideExplosionSpawn` | A particle read after it is freed, and a missing `FIXED` | The values are still there, and the explosion is 5 pixels off |
| `BeamTrailAlloc` | The first origin is 4096 times too small | Only the oldest point takes it, which is not drawn. Its attack box, on up to 9 frames, would have to meet an actor there |
| `SfxVoicesStop` | The key off is sent more times than needed | It does nothing to a voice already off |
| `SfxPlayVoice` | It tests the flags of the voice's previous sound | No sound source is ever set, so the test changes nothing |
| `CardReadFile` | A failed load wipes the buffer | The game's state is copied only from a good load |
| `RngNext` | The rotate copies the sign | The values stay even: each bit is set in 49.7 to 50.3 % of the calls |
| `WorldRenderModel` | It counts models before they are culled | Only the debug overlay shows the count, and nothing calls it |

## Nothing reaches them

Checked against the scripts and the data of the three discs, or against every caller in the C.

| Where | The bug | What it would take |
| --- | --- | --- |
| `ScriptOpTargetNearest`, `ScriptOpTargetFirst`, `ScriptOpTargetNearest3d`, `ScriptOpTargetRandom`, `ScriptOpSetList` | The bound of the list is one too high, or missing | List 15 or one below -1 in a search, any past 14 in `ScriptOpSetList` |
| `ScriptOpGlobalVar`, `ScriptOpIfGlobal`, `ScriptOpIfGlobalMask` | The bounds are too high: registers 15 and 16 pass as the index, and so does word 0x15E, one past the end of `g_ScriptGlobals` | An index in one of those registers, or that word |
| `ScriptOpPlaySound`, `ScriptOpSpawnPointId` | The mask lets register 15 through, which is the thread's `entity` | A script that stores into register 15 |
| `ScriptOpSetTurnRate`, `ScriptOpRemove`, `ScriptOpSwitch`, `ScriptOpRandomBranch`, `ScriptOpLoopEnd`, `ScriptOpIfPoint`, `ScriptOpSetSquashStretch` | A mode, count, id or factor out of range | An operand that no script has |
| `ScriptOpIfTargetPathFlag`, `ScriptOpSpawnParticlesInBox` | A skip before the operands are read, and one random point for all the particles | Opcodes 0x42 and 0x7A, which no script has |
| `ScriptOpSetTarget`, `ScriptOpGetContactBox` | A bad entity or no contact | A script that runs them without one |
| `ActorCreate` | A negative class, or a list past 14 | A record or a script with one |
| `EntityPoolInit`, `ParticlePoolInit`, `SpawnPointsInit` | A count of 0 or a full heap | A caller that passes 0, or a heap that is full just after it is reset |
| `RideLensFlareCreate`, `RideStarsCreate`, `RideObstaclesCreate`, `RideInit`, `RidePlayerContact`, `FreefallTrackCreate`, `FreefallInit` | The result of an allocation is not checked | A full pool or heap. They use at most 46 of the 50 actors, 41 of the 256 particles and 9824 bytes of the heap |
| `FreefallSegmentUpdate` | With no actor for a pickup it returns before it places the segment | A full pool. The free falls use at most 30 of the 50 actors |
| `FreefallObstacleCreate` | The bound of the obstacle's type lets 16 through, one past the table | A type 16 in a track. They go up to 13 |
| `PointExplosion`, `PointBoltStart`, `PointGroundBolt`, `BoltStripDraw`, `BoltUpdateDraw` | See each function | Points that no clip has, or that only the PROPGUY of level 8 has, where none is created |
| `NativeTiltOnContact`, `NativeRunPointHandler`, `NativeSpinAsWheel`, `NativePlaceAtBox`, `NativeSparks` | See each function | A script that runs them. No script reaches a call of the first four, and SPARKS, the class that calls `NativeSparks`, is never created |
| `NativeMeasureSlope`, `NativeOscillate` | A height left unset, and two axes at once | A path with a link for ROLLER, and a call with two axes |
| `PathPlace` | Past the end of a path it takes the step from the point where the actor was, not from the last one | A point past the end of its path |
| `SpawnPointsRestore` | `g_SpawnPoints` is not checked | A level with Wex and no `TRIG` chunk. Only the menus have none |
| `EntityAnimTick` | A part aimed by a script takes the turn of the one before | `ScriptOpAimAtEntity` with a part. The one use aims the whole actor |
| `LayerFlashTick`, `ReflectLayerDraw`, `WaveGridsInit`, `WaveGridsUpdateDraw` | Wrong brightness or place | A level that uses the flash, a dimmed split or the wave grids |
| `BeamTrailDraw` | A quad over 29000 units deep is linked past the end of the ordering table | The deepest the beam can be is 26559 |
| `StopSignDraw` | Its packet is linked to itself, so the GPU would never reach the end of the list | Nothing calls it |
| `CdMusicDebugPrint`, `SoundFind`, `SoundBankFirstId`, `SfxSetSourcePosition`, `CardTransferStep`, `CardTransferGetProgress`, `DebugOverlayDraw` | See each function | Nothing calls them |
| `DrawBox`, `DrawWorldBox` | Colour 9 is past the table | No caller passes it |
| `FileRead`, `CddBlockRead` | A long path writes past its buffer | Files read from a host computer |
| `MemMove`, `CddChunkHandle` | Up to 3 bytes too many, and an image uploaded with no room | A chunk that is not aligned, and a level that fills the VRAM |
| `SoundBankHeaderLoad`, `SfxPlayVoice` | A bank left without tables, and a negative volume | A level that loads bank 0 after bank 1, and a caller that passes one |
| `MovieStep` | The X is not scaled for 24 bit colour | A movie that is not at X 0 |
| `ResultsDigitsDraw`, `ResultsCountsSet` | One frame too many, and a division by 0 | A sheet of 15 frames (it has 20), and a kill in a level without enemies |
| `HENRY 0x0727` | Alone at the end of his path he would turn round with no wait and hang the game | A frame at the end with Wex ahead and near. The path code moves him back from it first |
| `WEX 0x05E2` | It counts down word 0xBD of `g_ScriptGlobals` (`pad2F4`) | Something that sets the word |

## Sony's library

`src/sdk` has 38 `//! @bug` comments. Besides the fog and the small motor above, these run in the game:

- `ClearImage` leaves the last line as it was when asked to clear all 512 (`_clr`). `LevelLoadingScreen` and `LevelLoad` ask for 512.
- `cd_set_alarm` shares one alarm. While music plays it is armed again every vertical blank, so a command that the drive never answers would not time out.
- `_spu_Fw` ignores its timeouts: if the SPU did not answer, `SpuIsTransferCompleted` would never return.

The last two need a fault of the console. Of the other 33 comments, 14 say why the game is not affected: the bug is not reached, needs such a fault or changes nothing. The other 19, 12 of them in the C library, do not say whether the game reaches them.
