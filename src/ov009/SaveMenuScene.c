#include "pad.h"

typedef struct {
    u8 unknown[0xc];
    void (*yieldCallback)(s32);
} SaveMenuTaskContext;

extern void *gSaveMenu;
extern u8 *gSaveMenuSlotIoBuffer;
extern u8 *gSaveMenuRewriteSourceBuffer;
extern s8 gSaveMenuReturnSceneId;
extern u16 gSaveMenuBackupLockId;

extern s32 SaveMenu_GetMode(void);
extern void MI_CpuFill8(void *destination, u32 fillValue, u32 byteCount);
extern void SndPlayer_FadeVolume(void *player, s32 fadeDuration, s32 volume);
extern void SaveMenu_ShowTerminalMessage(SaveMenuTaskContext *taskContext, u32 messageId);
extern s32 SaveMenu_ReadDirectoryBlocks(SaveMenuTaskContext *taskContext, void *directoryBlocksOut, void *backupLockIdAddress);
extern BOOL SaveMenu_ValidateDirectoryBlock(void *directoryBlock, s32 *validationErrorOut);
extern void SaveMenu_SetRememberedSlotIndex(s32 slotIndex);
extern void SaveMenu_SetOperationStatus(s32 status);


extern u32 SaveMenu_Initialize(SaveMenuTaskContext *taskContext);
extern void SaveMenu_Shutdown(SaveMenuTaskContext *taskContext);
extern u32 SaveMenu_WriteSlot(SaveMenuTaskContext *taskContext);
extern u32 SaveMenu_LoadSlot(SaveMenuTaskContext *taskContext);
extern u32 SaveMenu_RewriteSlotWithFlags(SaveMenuTaskContext *taskContext);
extern void SaveMenu_ShowMessageAndWait(SaveMenuTaskContext *taskContext, u32 messageId);

typedef struct {
    u32 sizeMode;
    u32 verticalAnchorMode;
    u32 transitionMode;
    u32 frameStyle;
    u16 xPlacementOperand;
    u16 yPlacementOperand;
    u32 pad;
    u32 titleSelector;
    u32 revealDelayMode;
    u32 openSoundSuppressed : 1;
    u32 closeSoundSuppressed : 1;
    u32 f2 : 1;
    u32 f3 : 1;
} MessageWindowConfig;

typedef struct { u32 w[4]; } MessageRecordAccess;

extern void Msg_CopyRecord(u16 messageId, MessageRecordAccess *recordOut);
extern u32 Obj_CreateMessageWindow(MessageWindowConfig *windowParameters, MessageRecordAccess *textInput);
extern void Obj_RequestOpenById(u32 objectId);
extern s32 Obj_GetStateById(u32 windowId);

u32 SaveMenu_OpenMessageWindow(SaveMenuTaskContext *taskContext, u32 messageId, s16 yPlacementOperand)
{
    MessageRecordAccess messageRecord;
    MessageWindowConfig windowConfig;
    u32 windowId;
    s32 one = 1;
    s32 zero = 0;

    Msg_CopyRecord((u16)messageId, &messageRecord);
    MI_CpuFill8(&windowConfig, 0, 0x24);
    windowConfig.sizeMode = 1;
    windowConfig.titleSelector = 0;
    windowConfig.f3 = 1;
    windowConfig.xPlacementOperand = 0x7fff;
    windowConfig.yPlacementOperand = yPlacementOperand;
    windowConfig.openSoundSuppressed = 0;
    windowConfig.closeSoundSuppressed = 0;
    windowConfig.f3 = 1;
    windowConfig.frameStyle = 0;
    windowConfig.revealDelayMode = 1;
    windowConfig.verticalAnchorMode = 0;
    windowConfig.sizeMode = 1;
    windowConfig.titleSelector = 0;
    windowConfig.transitionMode = 1;
    windowId = Obj_CreateMessageWindow(&windowConfig, &messageRecord);
    Obj_RequestOpenById(windowId);
    for (;;) {
        if (Obj_GetStateById(windowId) == 2) break;
        taskContext->yieldCallback(1);
    }
    return windowId;
}

#pragma push
typedef struct {
    u32 w[9];
} SaveMenuSummaryStorage;

typedef struct {
    u32 summaryPresent;
    SaveMenuSummaryStorage slotSummary;
} SaveMenuCachedSummaryAccess;

typedef struct {
    u8 pad[0x1c];
    u32 rowDisplayEnabled;
    u32 selectedSlotIndex;
    u8 pad24[0x1ec - 0x24];
    SaveMenuCachedSummaryAccess cachedSlotSummaries[3];
} SaveMenuSummaryLoadAccess;

typedef struct {
    u8 pad0[0xa];
    s8 rememberedSlotIndex;
    u8 pad0b[0x2c - 0xb];
    struct { u8 pad[8]; SaveMenuSummaryStorage slotSummary; } payloadRecords[4];
    u8 padend[0xdc - 0x2c - 4 * 0x2c];
} SaveMenuSummaryDirectoryBlockAccess;


extern s32 SaveMenu_GetLatestDirectoryIndex(void *buf);
extern s32 SaveMenu_FindSlotPayloadIndex(void *directoryBlock, s32 saveSlotIndex);
extern s32 SaveMenu_GetRememberedSlotIndex(void);

#pragma opt_strength_reduction off
void SaveMenu_LoadSlotSummaries(SaveMenuTaskContext *taskContext, s32 *summaryResultOut)
{
    s32 slotZeroPayloadIndex;
    s32 slotOnePayloadIndex;
    SaveMenuSummaryDirectoryBlockAccess *directoryBlock;
    s32 zero;
    s32 slotIndex;
    SaveMenuSummaryLoadAccess *menu;
    s32 directoryValidationError;

    directoryBlock = (SaveMenuSummaryDirectoryBlockAccess *)((u8 *)gSaveMenu + 0x34);
    slotIndex = 0;
    *summaryResultOut = slotIndex;
    zero = slotIndex;
    goto c1;
b1:
    ((SaveMenuSummaryLoadAccess *)gSaveMenu)->cachedSlotSummaries[slotIndex].summaryPresent = zero;
    slotIndex++;
c1:
    if (slotIndex < 3) goto b1;
    if (SaveMenu_ReadDirectoryBlocks(taskContext, directoryBlock, &gSaveMenuBackupLockId) == 1) {
        ((SaveMenuSummaryLoadAccess *)gSaveMenu)->selectedSlotIndex = 0;
        ((SaveMenuSummaryLoadAccess *)gSaveMenu)->rowDisplayEnabled = 1;
        *summaryResultOut = 4;
        return;
    }
    directoryBlock += SaveMenu_GetLatestDirectoryIndex(directoryBlock);
    if (SaveMenu_ValidateDirectoryBlock(directoryBlock, &directoryValidationError) == 0) {
        if (directoryValidationError == 3) {
            *summaryResultOut = 3;
        }
        SaveMenu_SetRememberedSlotIndex(0);
        ((SaveMenuSummaryLoadAccess *)gSaveMenu)->selectedSlotIndex = 0;
        ((SaveMenuSummaryLoadAccess *)gSaveMenu)->rowDisplayEnabled = 1;
        return;
    }
    slotZeroPayloadIndex = SaveMenu_FindSlotPayloadIndex(directoryBlock, 0);
    slotOnePayloadIndex = SaveMenu_FindSlotPayloadIndex(directoryBlock, 1);
    menu = gSaveMenu;
    if (slotZeroPayloadIndex < 0) {
        menu->cachedSlotSummaries[0].summaryPresent = 0;
        MI_CpuFill8(&menu->cachedSlotSummaries[0].slotSummary, 0, 0x24);
    } else {
        menu->cachedSlotSummaries[0].summaryPresent = 1;
        menu->cachedSlotSummaries[0].slotSummary = directoryBlock->payloadRecords[slotZeroPayloadIndex].slotSummary;
        ((u8 *)menu)[0x201] = 0;
    }
    menu = gSaveMenu;
    if (slotOnePayloadIndex < 0) {
        menu->cachedSlotSummaries[1].summaryPresent = 0;
        MI_CpuFill8(&menu->cachedSlotSummaries[1].slotSummary, 0, 0x24);
    } else {
        menu->cachedSlotSummaries[1].summaryPresent = 1;
        menu->cachedSlotSummaries[1].slotSummary = directoryBlock->payloadRecords[slotOnePayloadIndex].slotSummary;
        ((u8 *)menu)[0x229] = 0;
    }
    if (SaveMenu_GetRememberedSlotIndex() < 0) {
        s32 rememberedSlotIndex = directoryBlock->rememberedSlotIndex;
        if (rememberedSlotIndex >= 2) rememberedSlotIndex = 0;
        if (rememberedSlotIndex == 0) {
            if (slotZeroPayloadIndex < 0) rememberedSlotIndex = 1;
        }
        if (rememberedSlotIndex == 1) {
            if (slotOnePayloadIndex < 0) rememberedSlotIndex = 0;
        }
        SaveMenu_SetRememberedSlotIndex(rememberedSlotIndex);
    }
    ((SaveMenuSummaryLoadAccess *)gSaveMenu)->rowDisplayEnabled = 1;
    ((SaveMenuSummaryLoadAccess *)gSaveMenu)->selectedSlotIndex = SaveMenu_GetRememberedSlotIndex();
}
#pragma pop

void SaveMenu_ShowMessageAndSetStatus(SaveMenuTaskContext *taskContext, u32 messageId)
{
    SaveMenu_ShowMessageAndWait(taskContext, messageId);
    SaveMenu_SetOperationStatus(1);
}

typedef struct {
    u8 pad[0x30];
    s32 audioHandle;
} SaveMenuAudioAccess;


extern void SndPlayer_Start(s32 player, s32 sequenceId);
extern void Graphics_RequestScreenFadeFromFlags(s32 fadeFlags, s32 fadeDuration, s32 unusedParameter);
extern s32 Graphics_IsLastRequestedScreenFadeComplete(void);
extern s32 SaveMenu_InitializeBackupStorage(void);

s8 SaveMenu_Main(SaveMenuTaskContext *taskContext)
{
    s32 summaryResult;
    s32 backupInitResult;

    SaveMenu_SetOperationStatus(0);
    SaveMenu_Initialize(taskContext);
    SaveMenu_LoadSlotSummaries(taskContext, &summaryResult);
    SndPlayer_FadeVolume((void *)((SaveMenuAudioAccess *)gSaveMenu)->audioHandle, 1, 0x64);
    SndPlayer_Start(((SaveMenuAudioAccess *)gSaveMenu)->audioHandle, 0);
    Graphics_RequestScreenFadeFromFlags(0x20, 0x1e, 0);
    for (;;) {
        if (Graphics_IsLastRequestedScreenFadeComplete() != 0) break;
        taskContext->yieldCallback(1);
    }
    switch (summaryResult) {
    case 0:
        switch (SaveMenu_GetMode()) {
        case 0:
        case 3:
            SaveMenu_LoadSlot(taskContext);
            break;
        case 1:
            SaveMenu_WriteSlot(taskContext);
            break;
        case 2:
            SaveMenu_RewriteSlotWithFlags(taskContext);
            break;
        }
        break;
    case 4:
        SaveMenu_ShowTerminalMessage(taskContext, 0x90ab);
        break;
    case 3:
        SaveMenu_ShowMessageAndSetStatus(taskContext, 0xcb8f);
        backupInitResult = SaveMenu_InitializeBackupStorage();
        if (backupInitResult != 0 && backupInitResult != 2) {
            SaveMenu_ShowTerminalMessage(taskContext, backupInitResult == 0x400 ? 0x90a7 : 0x90ab);
        }
        if (SaveMenu_GetMode() == 1) {
            SaveMenu_WriteSlot(taskContext);
        }
        break;
    }
    SaveMenu_Shutdown(taskContext);
    return gSaveMenuReturnSceneId;
}
