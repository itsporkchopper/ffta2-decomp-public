#include "types.h"
typedef struct { u32 f0; u32 f4; u32 f8; void (*yieldCallback)(s32); } SubDisplaySetupTaskPrefixView;
typedef struct { u16 upperTextMessageId; u16 lowerTextMessageId; u8 setupTaskComplete : 1; u8 b : 1; u8 useBattleOrderUnitStrip : 1; } SubDisplaySetupRequestStateView;
extern SubDisplaySetupRequestStateView gMenuGraphicsSubDisplaySetupStateStorage;
extern struct { u8 pad[0x14]; u32 subDisplayState; } gMenuGraphicsSubDisplayTransitionOffsetX;
extern struct { u8 pad[0x1b0]; s32 unitStripState; } gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix;
extern s32 MenuGraphics_PrepareSubDisplayForMenu(s32);
extern void MenuGraphics_ClearUnitPreviewEntries(void);
extern void MenuGraphics_EnableAndLoadSharedSubResources(void);
extern s32 MenuGraphics_FinishAndUploadSharedResourcesThunk(void);
extern void MenuGraphics_StartSubDisplayMessageTransition(s32);
extern s32 Msg_LoadGroup(s32, s32, s32);
extern s32 MsgGroup_GetLoadState(s32);
extern void MenuGraphics_StartUpperSubDisplayTextTransition(u32);
extern void MsgGroup_Unload(s32);
extern void MenuGraphics_StartLowerSubDisplayTextTransition(u32);
extern s32 MenuGraphics_InitializeBattleOrderUnitStrip(void);
extern s32 MenuGraphics_InitializeCollectedUnitStrip(void);
extern void Bg_SetSubScroll(s32, s32, s32);
extern void UnitList_CollectUnits(s32, s32, void *, s32);
extern void MenuGraphics_BeginUnitBg2ImageLoad(u32);
extern u32 Mem_AllocSigned(s32, s32);
extern s32 MenuGraphics_FinishMirroredUnitBg2Images(u32, u32);
extern void Mem_FreeThunk(u32);
extern void Graphics_RequestBlackModeFadeIn(s32, s32);
extern s32 Graphics_IsScreenFadeComplete(s32);
void MenuGraphics_RunSubDisplaySetupTask(SubDisplaySetupTaskPrefixView *setupTask)
{
    u32 collectedUnits[6];
    s32 unitIndex;
    s32 upperMessageGroupLoadedHere, lowerMessageGroupLoadedHere;
    u32 mirroredImageBufferAddress, mirroredPaletteBufferAddress;
goto c1;
b1: setupTask->yieldCallback(1);
c1: if (MenuGraphics_PrepareSubDisplayForMenu(1) == 0) goto b1;
    gMenuGraphicsSubDisplayTransitionOffsetX.subDisplayState = 0xc;
    if (gMenuGraphicsSubDisplaySetupStateStorage.b == 1) {
        *(u8 *)((u8 *)&gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix + 0x76d) = 1;
        MenuGraphics_ClearUnitPreviewEntries();
    }
    MenuGraphics_EnableAndLoadSharedSubResources();
goto c2;
b2: setupTask->yieldCallback(1);
c2: if (MenuGraphics_FinishAndUploadSharedResourcesThunk() == 0) goto b2;
    MenuGraphics_StartSubDisplayMessageTransition(0);
    upperMessageGroupLoadedHere = Msg_LoadGroup(5, 0xe, 1);
    lowerMessageGroupLoadedHere = Msg_LoadGroup(5, 0xf, 1);
goto c3;
b3: setupTask->yieldCallback(1);
c3: if (MsgGroup_GetLoadState(0xe) != 2) goto b3;
goto c4;
b4: setupTask->yieldCallback(1);
c4: if (MsgGroup_GetLoadState(0xf) != 2) goto b4;
    { SubDisplaySetupRequestStateView *upperTextSetupState = &gMenuGraphicsSubDisplaySetupStateStorage; if (upperTextSetupState->upperTextMessageId != 0 && upperTextSetupState->b == 0) MenuGraphics_StartUpperSubDisplayTextTransition(upperTextSetupState->upperTextMessageId); }
    if (upperMessageGroupLoadedHere != 0) MsgGroup_Unload(0xe);
    { SubDisplaySetupRequestStateView *lowerTextSetupState = &gMenuGraphicsSubDisplaySetupStateStorage; u32 lowerTextMessageId = lowerTextSetupState->lowerTextMessageId; if (lowerTextMessageId != 0 && lowerTextSetupState->b == 0) MenuGraphics_StartLowerSubDisplayTextTransition(lowerTextMessageId); }
    if (lowerMessageGroupLoadedHere != 0) MsgGroup_Unload(0xf);
    if (gMenuGraphicsSubDisplaySetupStateStorage.useBattleOrderUnitStrip == 1) {
goto c5;
b5: setupTask->yieldCallback(1);
c5: if (MenuGraphics_InitializeBattleOrderUnitStrip() == 0) goto b5;
    } else {
goto c6;
b6: setupTask->yieldCallback(1);
c6: if (MenuGraphics_InitializeCollectedUnitStrip() == 0) goto b6;
    }
    if (gMenuGraphicsSubDisplaySetupStateStorage.b == 1) {
goto c7;
b7: setupTask->yieldCallback(1);
c7: if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.unitStripState != 1) goto b7;
        Bg_SetSubScroll(2, -4, 0);
        UnitList_CollectUnits(2, 0, collectedUnits, 6);
        unitIndex = 0;
        goto ci;
bi:
        if (collectedUnits[unitIndex] != 0) MenuGraphics_BeginUnitBg2ImageLoad(collectedUnits[unitIndex]);
        unitIndex++;
ci:
        if (unitIndex < 6) goto bi;
        mirroredImageBufferAddress = Mem_AllocSigned(5, 0xf00);
        mirroredPaletteBufferAddress = Mem_AllocSigned(5, 0xc0);
goto c8;
b8: setupTask->yieldCallback(1);
c8: if (MenuGraphics_FinishMirroredUnitBg2Images(mirroredImageBufferAddress, mirroredPaletteBufferAddress) == 0) goto b8;
        Mem_FreeThunk(mirroredImageBufferAddress);
        Mem_FreeThunk(mirroredPaletteBufferAddress);
    }
    Graphics_RequestBlackModeFadeIn(2, 0x1e);
    if (Graphics_IsScreenFadeComplete(2) == 0) setupTask->yieldCallback(1);
    gMenuGraphicsSubDisplaySetupStateStorage.setupTaskComplete = 1;
}
