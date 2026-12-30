# Architecture of the game

How the executable is organized and what it does from boot to a drawn frame. The comment at the top of each `include/<module>.h` describes its module in more detail; the `README.md` covers the build.

## Boot and the level loop

The start code of LIBSN (`src/sdk/libsn/snmain.s`) clears the bss and calls `GameMain` (`src/game/main.c`), which never returns:

1. It starts the CD, the GPU, the GTE, the memory card, the pads and the sound, and installs `VSyncSubmitFrame` and `DrawSyncGpuTime` as callbacks.
2. It plays the three boot movies (`MoviePlay`) and shows the loading screens of levels 17 and 40.
3. It then loops over the levels, starting at the main menu (`LEVEL_MAIN_MENU`): `LevelLoadingScreen`, `LevelLoad`, the frame loop until the level ends, and the choice of the next level.

The menus, the results screen and the continue screen are levels too, run by their scripts. `g_ScriptGlobals.vars.nextLevel` is the level to load and `levelEnd` ends the current one.

## A level's data

`s_LevelTable` (`src/game/level.c`) lists up to six blocks of `W9.CDD` per level; `W9.IDX` gives their offsets. `CddBlockLoad` (`src/game/cdd.c`) reads a block and hands each of its chunks to `CddChunkHandle`:

| Chunks | Data | Used by |
| --- | --- | --- |
| `VDAT`, `FR2D` | images, and the sheets of frames cut from them | `vram`, `sprite_table` |
| `MES2`, `FAC2`, `MRG2` | meshes, their faces and colours | `world`, `polys`, `blend` |
| `ENT2`, `VCIB`, `VC_A` | actor classes, their records and their scripts | `actor`, `script` |
| `KXPS` | animation clips | `anim` |
| `INST`, `IRGB`, `IRG2` | instances of the world's meshes and their colours | `world` |
| `CHDR`, `CPNT`, `CLNK`, `CCAM`, `CCMV` | paths, their points and links, camera keys, the models each key shows | `path`, `camera` |
| `TRIG` | spawn points | `trigger` |
| `ATX2` | animated textures | `cdd` |
| `SNBH`, `SNBD` | sound bank and its samples | `sound` |

The heap (`src/game/heap.c`) is reset before each level.

## A frame

The frame loop of `GameMain` runs once every two vertical blanks (`VSync(2)`, 30 frames per second), with one logic step per frame and no frame skip. A frame that takes longer slows the game down.

1. `FrameBeginSwapOt` switches the draw buffer and clears its ordering table; `HeapFlushDeferred` frees the primitives that buffer no longer needs.
2. `PadRead` reads both pads.
3. `LevelLogicFrame` (`src/game/level.c`) runs the level, below.
4. The iris transition, the particles, the pause menu, the animated textures and the queued text are updated and drawn.
5. After `DrawSync(0)` the frame is marked ready, and `VSyncSubmitFrame` sends it to the GPU at the next vertical blank.

`LevelLogicFrame`, when the game is not paused:

1. Pause codes, then the camera.
2. `SpawnPointsUpdate` creates the actors that come near the camera and removes those left behind.
3. `EntityListsRunScripts` runs the scripts.
4. Properties, velocity, motion and animation of every entity, in that order.
5. `CollisionAddModelBoxes` places the boxes and points of the animation frames, `EntityListsRunPoints` runs the effects of the points, and `CollisionPass` tests the boxes and fires the events.
6. The HUD's values.

Paused or not, it then draws the HUD, the background layers, the world's models around the camera's path, the entities and their shadows. While paused it only runs the scripts of the entities marked `ENTITY_RUN_PAUSED` and each entity's `pauseDraw` hook.

## Entities and scripts

An actor is an `Entity` (its place and its parts) with an `EntityData` (everything else), taken from a pool of 50 or 60 and linked in one of the 15 lists of `g_EntityLists`. The list decides which entities it can collide with (`CollisionPass`).

Most of the behaviour of the actors, and of the menus, is not in the executable but in bytecode scripts in `W9.CDD`. An entity has three script threads of its own and a list of extra ones. `ScriptThreadRun` (`src/game/script.c`) runs a thread until a handler ends its turn; `s_ScriptOpcodes` has the 188 opcodes. Three things leave the bytecode:

- opcode 0x3E calls a native of `src/game/script_native.c` (the Rig's beam, the weapons, the particle emitter);
- opcode 0x98 calls a routine of `src/game/ride.c`, which holds the hover bike, beast and free fall levels;
- opcode 0x59 reads and writes the words of `g_ScriptGlobals`, which the C code names in `ScriptGlobalVars`.

Events (a hit, a touch, a death) start the script that the actor's `VcibRecord` gives for them (`EntityFireEvent`).

[SCRIPTS.md](SCRIPTS.md) explains the language and how to read the scripts as text.

An entity moves either freely or along one of the level's paths (`PROPS_ON_PATH`). On a path, its state is a point, a step and a distance (`PathState`), and the camera takes its position from the keys of the path of the entity it follows.

## Modules

Grouped by what they do. The link order, the boundaries and their evidence are in `config/game_modules.txt`; the names of the modules are this project's.

| Area | Modules |
| --- | --- |
| Main loop and level | `main`, `level`, `frame`, `prof` |
| Entities | `actor`, `entity_event`, `entity_script`, `trigger`, `anim`, `entity_point` |
| Movement and collision | `physics`, `path`, `collision_box`, `collision`, `solid` |
| Scripts | `script`, `script_native`, `script_globals`, `ride` |
| World drawing | `world`, `polys`, `blend`, `camera`, `tiles`, `lines` |
| Sprites and effects | `sprite_table`, `sprite`, `particle`, `particle_fx`, `beam_trail` |
| Screens and text | `text`, `hud`, `results`, `movie` |
| Data and devices | `cd`, `cdd`, `vram`, `heap`, `music`, `sound`, `pad`, `card`, `rng` |

`polys` and `blend` are hand-written assembly. `shared`, `sine_table`, `zero_block` and `mod_800239D8` hold what has no known module (`README.md`, "Translation units").

After the game code comes the Sony library, one unit per PsyQ object under `src/sdk/`.
