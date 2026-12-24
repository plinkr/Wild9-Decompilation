// SPDX-License-Identifier: AGPL-3.0-or-later
#include "include_asm.h"

INCLUDE_UNIT("game/main");
INCLUDE_UNIT("game/tiles");
INCLUDE_UNIT("game/level");
INCLUDE_UNIT("game/physics");
INCLUDE_UNIT("game/path");
INCLUDE_ASM("asm/nonmatchings/main", func_8001A614);
INCLUDE_UNIT("game/world");
INCLUDE_UNIT("game/lines");
INCLUDE_UNIT("game/cd");
INCLUDE_UNIT("game/music");
INCLUDE_UNIT("game/pad");
INCLUDE_UNIT("game/heap");
INCLUDE_UNIT("game/frame");
INCLUDE_UNIT("game/rng");
INCLUDE_UNIT("game/cdd");
INCLUDE_UNIT("game/vram");
INCLUDE_UNIT("game/camera");
#include "functions/func_800239D8.c"
INCLUDE_ASM("asm/nonmatchings/main", func_800239E0);
INCLUDE_ASM("asm/nonmatchings/main", func_80023E3C);
INCLUDE_ASM("asm/nonmatchings/main", func_80024240);
INCLUDE_ASM("asm/nonmatchings/main", func_800242D8);
INCLUDE_ASM("asm/nonmatchings/main", func_80024300);
INCLUDE_ASM("asm/nonmatchings/main", func_80024328);
INCLUDE_ASM("asm/nonmatchings/main", func_80024398);
INCLUDE_ASM("asm/nonmatchings/main", BlendKeyRotThreeQuarters);
INCLUDE_ASM("asm/nonmatchings/main", func_8002455C);
INCLUDE_ASM("asm/nonmatchings/main", func_80024578);
INCLUDE_ASM("asm/nonmatchings/main", func_800245B8);
INCLUDE_UNIT("game/anim");
INCLUDE_UNIT("game/collision_box");
INCLUDE_UNIT("game/text");
INCLUDE_UNIT("game/sprite_table");
INCLUDE_UNIT("game/sprite");
INCLUDE_UNIT("game/particle");
INCLUDE_UNIT("game/solid");
INCLUDE_UNIT("game/actor");
INCLUDE_UNIT("game/collision");
INCLUDE_UNIT("game/entity_event");
INCLUDE_UNIT("game/script_native");
INCLUDE_UNIT("game/script");
INCLUDE_UNIT("game/ride");
INCLUDE_UNIT("game/entity_script");
INCLUDE_UNIT("game/trigger");
INCLUDE_UNIT("game/beam_trail");
INCLUDE_UNIT("game/entity_point");
INCLUDE_UNIT("game/sound");
INCLUDE_UNIT("game/particle_fx");
INCLUDE_UNIT("game/hud");
INCLUDE_UNIT("game/results");
INCLUDE_UNIT("game/script_globals");
INCLUDE_UNIT("game/prof");
INCLUDE_UNIT("game/card");
INCLUDE_UNIT("game/movie");
INCLUDE_ASM("asm/nonmatchings/main", _bu_init);
INCLUDE_ASM("asm/nonmatchings/main", OpenEvent);
INCLUDE_ASM("asm/nonmatchings/main", CloseEvent);
INCLUDE_ASM("asm/nonmatchings/main", TestEvent);
INCLUDE_ASM("asm/nonmatchings/main", EnableEvent);
INCLUDE_ASM("asm/nonmatchings/main", EnterCriticalSection);
INCLUDE_ASM("asm/nonmatchings/main", ExitCriticalSection);
INCLUDE_ASM("asm/nonmatchings/main", open);
INCLUDE_ASM("asm/nonmatchings/main", lseek);
INCLUDE_ASM("asm/nonmatchings/main", read);
INCLUDE_ASM("asm/nonmatchings/main", write);
INCLUDE_ASM("asm/nonmatchings/main", close);
INCLUDE_ASM("asm/nonmatchings/main", format);
INCLUDE_ASM("asm/nonmatchings/main", nextfile);
INCLUDE_UNIT("sdk/libapi/counter");
INCLUDE_UNIT("sdk/libapi/first");
INCLUDE_ASM("asm/nonmatchings/main", firstfile2);
INCLUDE_UNIT("sdk/libetc/vsync");
INCLUDE_ASM("asm/nonmatchings/main", ChangeClearPAD);
INCLUDE_ASM("asm/nonmatchings/main", ChangeClearRCnt);
INCLUDE_UNIT("sdk/libetc/intr");
INCLUDE_ASM("asm/nonmatchings/main", _96_remove);
INCLUDE_ASM("asm/nonmatchings/main", ReturnFromException);
INCLUDE_ASM("asm/nonmatchings/main", ResetEntryInt);
INCLUDE_ASM("asm/nonmatchings/main", HookEntryInt);
INCLUDE_UNIT("sdk/libetc/intr_vb");
INCLUDE_UNIT("sdk/libetc/intr_dma");
INCLUDE_UNIT("sdk/libc2/memcpy");
INCLUDE_UNIT("sdk/libc2/memset");
INCLUDE_UNIT("sdk/libc2/strcat");
INCLUDE_UNIT("sdk/libc2/strcmp");
INCLUDE_UNIT("sdk/libc2/strcpy");
INCLUDE_UNIT("sdk/libc2/strlen");
INCLUDE_UNIT("sdk/libc2/printf");
INCLUDE_UNIT("sdk/libc2/prnt");
INCLUDE_UNIT("sdk/libc2/ctype");
INCLUDE_UNIT("sdk/libc2/memchr");
INCLUDE_UNIT("sdk/libc2/putchar");
INCLUDE_UNIT("sdk/libc2/sprintf");
INCLUDE_UNIT("sdk/libc2/memmove");
INCLUDE_UNIT("sdk/libc2/puts");
INCLUDE_ASM("asm/nonmatchings/main", setjmp);
INCLUDE_ASM("asm/nonmatchings/main", longjmp);
INCLUDE_ASM("asm/nonmatchings/main", exit);
#include "functions/LoadTPage.c"
#include "functions/LoadClut.c"
#include "functions/LoadClut2.c"
#include "functions/SetDefDrawEnv.c"
#include "functions/SetDefDispEnv.c"
INCLUDE_UNIT("sdk/libetc/vmode");
#include "functions/ResetGraph.c"
#include "functions/SetGraphDebug.c"
#include "functions/SetGraphQueue.c"
#include "functions/GetGraphDebug.c"
#include "functions/DrawSyncCallback.c"
#include "functions/SetDispMask.c"
#include "functions/DrawSync.c"
#include "functions/func_8005A078.c"
#include "functions/ClearImage.c"
#include "functions/ClearImage2.c"
#include "functions/LoadImage.c"
#include "functions/StoreImage.c"
#include "functions/MoveImage.c"
#include "functions/ClearOTag.c"
#include "functions/ClearOTagR.c"
#include "functions/DrawPrim.c"
#include "functions/DrawOTag.c"
#include "functions/PutDrawEnv.c"
#include "functions/DrawOTagEnv.c"
#include "functions/GetDrawEnv.c"
#include "functions/PutDispEnv.c"
#include "functions/GetDispEnv.c"
#include "functions/GetODE.c"
#include "functions/SetTexWindow.c"
#include "functions/SetDrawArea.c"
#include "functions/SetDrawOffset.c"
#include "functions/SetPriority.c"
#include "functions/SetDrawStp.c"
#include "functions/SetDrawMode.c"
#include "functions/SetDrawEnv.c"
#include "functions/func_8005B130.c"
#include "functions/func_8005B3A0.c"
#include "functions/func_8005B3C0.c"
#include "functions/func_8005B458.c"
#include "functions/func_8005B4F0.c"
#include "functions/func_8005B50C.c"
#include "functions/func_8005B58C.c"
#include "functions/func_8005B5A4.c"
#include "functions/func_8005B684.c"
#include "functions/func_8005B8B4.c"
#include "functions/func_8005BAF0.c"
#include "functions/func_8005BD70.c"
#include "functions/func_8005BD94.c"
#include "functions/func_8005BDA8.c"
#include "functions/func_8005BDE8.c"
#include "functions/func_8005BE30.c"
#include "functions/func_8005BE60.c"
#include "functions/func_8005BE84.c"
#include "functions/func_8005C134.c"
#include "functions/func_8005C394.c"
#include "functions/func_8005C4E4.c"
#include "functions/func_8005C620.c"
#include "functions/func_8005C654.c"
#include "functions/func_8005C798.c"
#include "functions/LoadImage2.c"
#include "functions/StoreImage2.c"
#include "functions/MoveImage2.c"
#include "functions/DrawOTag2.c"
#include "functions/func_8005CC50.c"
#include "functions/func_8005CC78.c"
INCLUDE_ASM("asm/nonmatchings/main", GPU_cw);
#include "functions/GetTPage.c"
#include "functions/GetClut.c"
#include "functions/SetDrawMove.c"
INCLUDE_UNIT("sdk/libgte/fog_02");
INCLUDE_ASM("asm/nonmatchings/main", InitGeom);
INCLUDE_ASM("asm/nonmatchings/main", SetVertex0);
INCLUDE_ASM("asm/nonmatchings/main", SetVertex1);
INCLUDE_ASM("asm/nonmatchings/main", SetVertex2);
INCLUDE_ASM("asm/nonmatchings/main", SetVertexTri);
INCLUDE_ASM("asm/nonmatchings/main", SetRGBfifo);
INCLUDE_ASM("asm/nonmatchings/main", SetIR123);
INCLUDE_ASM("asm/nonmatchings/main", SetIR0);
INCLUDE_ASM("asm/nonmatchings/main", SetSZfifo3);
INCLUDE_ASM("asm/nonmatchings/main", SetSZfifo4);
INCLUDE_ASM("asm/nonmatchings/main", SetSXSYfifo);
INCLUDE_ASM("asm/nonmatchings/main", SetRii);
INCLUDE_ASM("asm/nonmatchings/main", SetMAC123);
INCLUDE_ASM("asm/nonmatchings/main", SetData32);
INCLUDE_ASM("asm/nonmatchings/main", SetDQA);
INCLUDE_ASM("asm/nonmatchings/main", SetDQB);
INCLUDE_ASM("asm/nonmatchings/main", SetFarColor);
INCLUDE_UNIT("sdk/libgte/ratan");
INCLUDE_ASM("asm/nonmatchings/main", _patch_gte);
INCLUDE_ASM("asm/nonmatchings/main", func_8005D270);
INCLUDE_ASM("asm/nonmatchings/main", FlushCache);
#include "functions/SpuInit.c"
#include "functions/_SpuInit.c"
#include "functions/SpuStart.c"
#include "functions/_spu_init.c"
#include "functions/func_8005D6B4.c"
#include "functions/_spu_FiDMA.c"
#include "functions/_spu_Fr_.c"
#include "functions/_spu_t.c"
#include "functions/_spu_Fw.c"
#include "functions/_spu_Fr.c"
#include "functions/_spu_FsetRXX.c"
#include "functions/_spu_FsetRXXa.c"
#include "functions/_spu_FgetRXXa.c"
#include "functions/_spu_FsetPCR.c"
#include "functions/func_8005DEBC.c"
#include "functions/func_8005DEE4.c"
#include "functions/_spu_Fw1ts.c"
INCLUDE_ASM("asm/nonmatchings/main", DeliverEvent);
#include "functions/_SpuDataCallback.c"
#include "functions/SpuFlush.c"
#include "functions/SpuSetKey.c"
#include "functions/SpuGetKeyStatus.c"
#include "functions/SpuRead.c"
#include "functions/SpuSetTransferStartAddr.c"
#include "functions/SpuSetTransferMode.c"
#include "functions/SpuIsTransferCompleted.c"
#include "functions/SpuSetCommonAttr.c"
#include "functions/SpuRGetAllKeysStatus.c"
#include "functions/SpuGetAllKeysStatus.c"
#include "functions/SpuSetVoiceVolume.c"
#include "functions/SpuSetVoicePitch.c"
#include "functions/SpuSetVoiceStartAddr.c"
#include "functions/SpuSetVoiceADSRAttr.c"
#include "functions/SpuSetVoiceAttr.c"
#include "functions/_spu_2pitch.c"
#include "functions/_spu_note2pitch.c"
#include "functions/_spu_pitch2note.c"
#include "functions/SpuSetCommonMasterVolume.c"
#include "functions/SpuSetCommonCDVolume.c"
#include "functions/SpuSetCommonCDMix.c"
#include "functions/SpuGetCommonMasterVolume.c"
#include "functions/SpuGetCommonCDVolume.c"
INCLUDE_ASM("asm/nonmatchings/main", PCopen);
INCLUDE_ASM("asm/nonmatchings/main", PCclose);
INCLUDE_ASM("asm/nonmatchings/main", PClseek);
INCLUDE_ASM("asm/nonmatchings/main", PCcreat);
INCLUDE_ASM("asm/nonmatchings/main", entrypoint);
INCLUDE_ASM("asm/nonmatchings/main", __main);
INCLUDE_ASM("asm/nonmatchings/main", __do_global_dtors);
INCLUDE_ASM("asm/nonmatchings/main", InitHeap);
INCLUDE_UNIT("sdk/libsn/read");
INCLUDE_ASM("asm/nonmatchings/main", _SN_read);
INCLUDE_UNIT("sdk/libsn/write");
INCLUDE_ASM("asm/nonmatchings/main", _SN_write);
INCLUDE_ASM("asm/nonmatchings/main", _card_info);
INCLUDE_ASM("asm/nonmatchings/main", _card_load);
INCLUDE_ASM("asm/nonmatchings/main", _card_read);
INCLUDE_ASM("asm/nonmatchings/main", _new_card);
INCLUDE_ASM("asm/nonmatchings/main", _card_status);
INCLUDE_ASM("asm/nonmatchings/main", _card_wait);
INCLUDE_UNIT("sdk/libcard/card");
INCLUDE_ASM("asm/nonmatchings/main", _card_write);
INCLUDE_UNIT("sdk/libcard/init");
INCLUDE_UNIT("sdk/libapi/pad");
INCLUDE_ASM("asm/nonmatchings/main", InitPAD2);
INCLUDE_ASM("asm/nonmatchings/main", StartPAD2);
INCLUDE_ASM("asm/nonmatchings/main", StopPAD2);
INCLUDE_ASM("asm/nonmatchings/main", PAD_init2);
INCLUDE_ASM("asm/nonmatchings/main", SysEnqIntRP);
INCLUDE_ASM("asm/nonmatchings/main", SysDeqIntRP);
INCLUDE_ASM("asm/nonmatchings/main", EnablePAD);
INCLUDE_ASM("asm/nonmatchings/main", DisablePAD);
INCLUDE_ASM("asm/nonmatchings/main", _patch_pad);
INCLUDE_ASM("asm/nonmatchings/main", _remove_ChgclrPAD);
INCLUDE_ASM("asm/nonmatchings/main", InitCARD2);
INCLUDE_ASM("asm/nonmatchings/main", StartCARD2);
INCLUDE_ASM("asm/nonmatchings/main", StopCARD2);
INCLUDE_ASM("asm/nonmatchings/main", func_80060154);
INCLUDE_ASM("asm/nonmatchings/main", func_80060198);
INCLUDE_ASM("asm/nonmatchings/main", _patch_card);
INCLUDE_ASM("asm/nonmatchings/main", _patch_card2);
INCLUDE_ASM("asm/nonmatchings/main", _copy_memcard_patch);
INCLUDE_ASM("asm/nonmatchings/main", _ExitCard);
#include "functions/StSetRing.c"
#include "functions/CdGetToc.c"
#include "functions/CdGetToc2.c"
#include "functions/CdInit.c"
#include "functions/func_8006067C.c"
#include "functions/func_800606A4.c"
#include "functions/func_800606CC.c"
#include "functions/CdStatus.c"
#include "functions/CdMode.c"
#include "functions/CdLastCom.c"
#include "functions/CdLastPos.c"
#include "functions/CdReset.c"
#include "functions/CdFlush.c"
#include "functions/CdSetDebug.c"
#include "functions/CdComstr.c"
#include "functions/CdIntstr.c"
#include "functions/CdSync.c"
#include "functions/CdReady.c"
#include "functions/CdSyncCallback.c"
#include "functions/CdReadyCallback.c"
#include "functions/CdControl.c"
#include "functions/CdControlF.c"
#include "functions/CdControlB.c"
#include "functions/CdMix.c"
#include "functions/CdGetSector.c"
#include "functions/CdGetSector2.c"
#include "functions/CdDataCallback.c"
#include "functions/CdDataSync.c"
#include "functions/CdIntToPos.c"
#include "functions/CdPosToInt.c"
#include "functions/func_80060E88.c"
#include "functions/CD_sync.c"
#include "functions/CD_ready.c"
#include "functions/CD_cw.c"
#include "functions/CD_vol.c"
#include "functions/CD_flush.c"
#include "functions/CD_initvol.c"
#include "functions/CD_initintr.c"
#include "functions/CD_init.c"
#include "functions/CD_datasync.c"
#include "functions/CD_getsector.c"
#include "functions/CD_getsector2.c"
#include "functions/CD_set_test_parmnum.c"
#include "functions/func_80062510.c"
#include "functions/CdSearchFile.c"
#include "functions/func_800628C0.c"
#include "functions/func_800628E0.c"
#include "functions/func_80062BA4.c"
#include "functions/func_80062C48.c"
#include "functions/func_80062EE4.c"
INCLUDE_UNIT("sdk/libc2/strncmp");
#include "functions/func_80062FD8.c"
#include "functions/func_80063238.c"
#include "functions/func_80063304.c"
#include "functions/CdReadBreak.c"
#include "functions/CdRead.c"
#include "functions/CdReadSync.c"
#include "functions/CdReadCallback.c"
#include "functions/CdReadMode.c"
#include "functions/CdRead2.c"
#include "functions/func_8006380C.c"
#include "functions/StClearRing.c"
#include "functions/StUnSetRing.c"
#include "functions/data_ready_callback.c"
#include "functions/StGetBackloc.c"
#include "functions/StSetStream.c"
#include "functions/StFreeRing.c"
#include "functions/init_ring_status.c"
#include "functions/StGetNext.c"
#include "functions/StSetMask.c"
#include "functions/StCdInterrupt.c"
#include "functions/func_80064584.c"
#include "functions/func_800645B0.c"
#include "functions/PadChkVsync.c"
#include "functions/PadStartCom.c"
#include "functions/PadStopCom.c"
#include "functions/PadChkMtap.c"
#include "functions/PadGetState.c"
#include "functions/PadInfoMode.c"
#include "functions/PadInfoAct.c"
#include "functions/PadInfoComb.c"
#include "functions/PadSetActAlign.c"
#include "functions/PadSetMainMode.c"
#include "functions/PadSetAct.c"
#include "functions/PadEnableCom.c"
#include "functions/_padSetVsyncParam.c"
#include "functions/func_80064D5C.c"
#include "functions/func_80064DC4.c"
#include "functions/_padChkVsync.c"
#include "functions/_padStartCom.c"
#include "functions/_padStopCom.c"
#include "functions/_padInitSioMode.c"
#include "functions/func_800653AC.c"
#include "functions/_padSioRW.c"
#include "functions/_padSioRW2.c"
#include "functions/_padClrIntSio0.c"
#include "functions/_padWaitRXready.c"
#include "functions/_padSetAct.c"
#include "functions/_padSetCmd.c"
#include "functions/_padSendAtLoadInfo.c"
#include "functions/_padRecvAtLoadInfo.c"
#include "functions/_padGetActSize.c"
#include "functions/_padLoadActInfo.c"
#include "functions/func_80065E04.c"
#include "functions/func_80065EAC.c"
#include "functions/_padSetActAlign.c"
#include "functions/func_8006630C.c"
#include "functions/func_80066328.c"
#include "functions/_padSetMainMode.c"
#include "functions/func_80066488.c"
#include "functions/func_800664DC.c"
#include "functions/_padCmdParaMode.c"
#include "functions/func_8006655C.c"
#include "functions/func_80066570.c"
#include "functions/func_80066590.c"
#include "functions/func_800665B0.c"
#include "functions/func_800665D0.c"
#include "functions/func_800665E8.c"
#include "functions/func_80066630.c"
#include "functions/func_80066708.c"
#include "functions/func_800667B4.c"
#include "functions/func_80066840.c"
#include "functions/PadInitDirect.c"
#include "functions/func_80066D58.c"
#include "functions/func_80066DC0.c"
#include "functions/func_80066EB4.c"
#include "functions/func_80066EC4.c"
#include "functions/func_80066F80.c"
#include "functions/func_800671FC.c"
#include "functions/func_80067234.c"
INCLUDE_UNIT("sdk/libc2/bzero");
#include "functions/_padInitDirSeq.c"
#include "functions/func_800672BC.c"
#include "functions/func_800673CC.c"
#include "functions/_dirFailAuto.c"
#include "functions/func_80067710.c"
#include "functions/setRC2wait.c"
#include "functions/chkRC2wait.c"
#include "functions/DecDCTReset.c"
#include "functions/DecDCTGetEnv.c"
#include "functions/DecDCTPutEnv.c"
#include "functions/DecDCTBufSize.c"
#include "functions/DecDCTin.c"
#include "functions/DecDCTout.c"
#include "functions/DecDCTinSync.c"
#include "functions/DecDCToutSync.c"
#include "functions/DecDCTinCallback.c"
#include "functions/DecDCToutCallback.c"
#include "functions/func_80067AC8.c"
#include "functions/func_80067BB8.c"
#include "functions/func_80067C48.c"
#include "functions/func_80067CD4.c"
#include "functions/func_80067D68.c"
#include "functions/func_80067DFC.c"
#include "functions/func_80067E14.c"
INCLUDE_ASM("asm/nonmatchings/main", DecDCTvlcSize2);
INCLUDE_ASM("asm/nonmatchings/main", DecDCTvlc2);
INCLUDE_UNIT("sdk/libpress/build");
INCLUDE_UNIT("sdk/libds/dscb");
