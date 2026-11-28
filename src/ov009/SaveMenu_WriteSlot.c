#include "types.h"

typedef struct { u8 pad[0xc]; void (*yieldCallback)(s32); } SaveMenuWriteTaskContextView;

typedef struct {
    u32 w[7];
    u16 h1c;
    u16 h1e;
    u32 w20;
} SaveSlotSummaryCopyView;

typedef struct {
    u8 pad0[4];
    u8 payloadRecordPresent;
    u8 availableForWrite;
    s8 saveSlotIndex;
    s8 secondaryPayloadIndex;
    SaveSlotSummaryCopyView slotSummary;
} SaveDirectoryPayloadRecordView;

typedef struct {
    u8 checksumBytes[4];
    u32 directorySequence;
    u8 pad8[2];
    s8 rememberedSlotIndex;
    u8 padB[0x2c - 0xb];
    SaveDirectoryPayloadRecordView payloadRecords[4];
} SaveDirectoryBlockView;

typedef struct {
    u32 summaryPresent;
    SaveSlotSummaryCopyView slotSummary;
} SaveMenuCachedSlotSummaryView;

typedef struct {
    u8 pad0[0x20];
    s32 selectedSlotIndex;
    u8 pad24[0x28 - 0x24 + 4];
    u32 w2c;
    u8 pad30[4];
    SaveDirectoryBlockView directoryBlocks[2];
    SaveMenuCachedSlotSummaryView cachedSlotSummaries[1];
} SaveMenuSlotWriteRuntimePrefixView;

extern SaveMenuSlotWriteRuntimePrefixView *gSaveMenu;
extern u8 *gSaveMenuRewriteSourceBuffer;
extern u8 *gSaveMenuSlotIoBuffer;
extern u8 gSaveMenuBackupLockId[];

extern s32 SaveMenu_GetRememberedSlotIndex(void);
extern s32 SaveMenu_GetMode(void);
extern s32 SaveMenu_SelectSlot(SaveMenuWriteTaskContextView *taskContext, s32 mode, s32 initialSlotIndex);
extern s32 Obj_RunMessagePromptAndCompareChoice(void *, u32, u32, u32, u32, u32);
extern s32 SaveMenu_ReadDirectoryBlocks(SaveMenuWriteTaskContextView *taskContext, void *directoryBlocksOut, void *backupLockIdAddress);
extern void SaveMenu_ShowTerminalMessage(SaveMenuWriteTaskContextView *taskContext, u32 messageId);
extern s32 SaveMenu_GetLatestDirectoryIndex(void *directoryBlocks);
extern s32 SaveMenu_ValidateDirectoryBlock(void *directoryBlock, void *validationErrorOut);
extern void SaveMenu_InitializeDirectoryBlock(void *directoryBlock, s32 saveSlotIndex, s32 secondaryPayloadIndex);
extern void SaveMenu_BuildSlotSummary(void *summaryOut, u32 returnSceneId);
extern void *SaveData_GetMainBlock(void);
extern void SaveData_PausePlayTime(void);
extern void SaveData_ResumePlayTime(void);
extern void SaveMenu_HandleSlotReadError(SaveMenuWriteTaskContextView *c, u32 *p, s32 idx, u32 flag);
extern s32 SaveMenu_FindSlotPayloadIndex(void *directoryBlock, s32 saveSlotIndex);
extern void Text_SetPrimaryArgument(s32 value);
extern s32 SaveMenu_ReadAndDecodeMainPayload(SaveMenuWriteTaskContextView *c, s32 x, void *p, void *q);
extern s32 SaveMenu_WriteDirectoryBlock(SaveMenuWriteTaskContextView *taskContext, void *directoryBlock, s32 directoryIndex, void *backupLockIdAddress);
extern s32 SaveMenu_FindFreePayloadIndex(void *directoryBlock);
extern u32 SaveMenu_OpenMessageWindow(SaveMenuWriteTaskContextView *taskContext, u32 messageId, u32 yPlacementOperand);
extern void SaveMenu_EncodeMainPayload(void *encodedPayloadOut, void *mainSaveBlock);
extern s32 SaveMenu_WriteEncodedMainPayload(SaveMenuWriteTaskContextView *taskContext, s32 payloadIndex, void *encodedPayload, void *backupLockIdAddress);
extern void SaveMenu_HandleWriteError(SaveMenuWriteTaskContextView *taskContext, u32 *messageWindowIdInOut, s32 k);
extern void Obj_CloseAndDestroy(SaveMenuWriteTaskContextView *taskContext, void *windowIdInOut, u32 skipCloseRequest);
extern void SaveMenu_ShowMessageAndWait(SaveMenuWriteTaskContextView *taskContext, u32 messageId);
extern void SaveMenu_SetRememberedSlotIndex(s8 slotIndex);
extern void SaveMenu_SetOperationStatus(s32 status);

u32 SaveMenu_WriteSlot(SaveMenuWriteTaskContextView *taskContext)
{
    u32 directoryValidationError;
    u32 progressWindowId;
    s32 selectedSlotIndex;
    s32 latestDirectoryIndex;
    s32 existingPayloadIndex;
    s32 newPayloadIndex;
    s32 rewriteOriginalDirectoryPending;
    SaveDirectoryBlockView *directoryBlock;
    SaveDirectoryPayloadRecordView *newPayloadRecord;
    SaveSlotSummaryCopyView *slotSummary;
    u32 progressMessageId;

    selectedSlotIndex = SaveMenu_GetRememberedSlotIndex();
    for (;;) {
        selectedSlotIndex = SaveMenu_SelectSlot(taskContext, SaveMenu_GetMode(), selectedSlotIndex);
        if (selectedSlotIndex < 0) {
            return 0;
        }
        directoryBlock = gSaveMenu->directoryBlocks;
        if (SaveMenu_ReadDirectoryBlocks(taskContext, directoryBlock, gSaveMenuBackupLockId) == 1) {
            SaveMenu_ShowTerminalMessage(taskContext, 0x90ab);
            return 4;
        }
        rewriteOriginalDirectoryPending = 0;
        latestDirectoryIndex = SaveMenu_GetLatestDirectoryIndex(directoryBlock);
        directoryBlock = &directoryBlock[latestDirectoryIndex];
        if (SaveMenu_ValidateDirectoryBlock(directoryBlock, &directoryValidationError) == 0) {
            SaveMenu_InitializeDirectoryBlock(directoryBlock, selectedSlotIndex, -1);
            newPayloadIndex = 0;
            existingPayloadIndex = -1;
            rewriteOriginalDirectoryPending = 1;
        } else {
            existingPayloadIndex = SaveMenu_FindSlotPayloadIndex(directoryBlock, selectedSlotIndex);
            if (existingPayloadIndex >= 0) {
                Text_SetPrimaryArgument(selectedSlotIndex + 1);
                if (Obj_RunMessagePromptAndCompareChoice(taskContext, 0xcb85, 0x40, 0, 0, 0) != 0) {
                    continue;
                }
                taskContext->yieldCallback(8);
            }
            newPayloadIndex = SaveMenu_FindFreePayloadIndex(directoryBlock);
            if (existingPayloadIndex >= 0) {
                directoryBlock->payloadRecords[existingPayloadIndex].availableForWrite = 1;
            }
            newPayloadRecord = &directoryBlock->payloadRecords[newPayloadIndex];
            newPayloadRecord->payloadRecordPresent = 1;
            newPayloadRecord->availableForWrite = 0;
            newPayloadRecord->saveSlotIndex = selectedSlotIndex;
            newPayloadRecord->secondaryPayloadIndex = -1;
            directoryBlock->directorySequence++;
            directoryBlock->rememberedSlotIndex = selectedSlotIndex;
            if (directoryBlock->directorySequence == 0) {
                directoryBlock->directorySequence = 1;
                rewriteOriginalDirectoryPending = 1;
            }
        }
        gSaveMenu->w2c = 1;
        if (existingPayloadIndex < 0) {
            progressMessageId = 0xcb84;
        } else {
            progressMessageId = 0x90a5;
        }
        Text_SetPrimaryArgument(selectedSlotIndex + 1);
        progressWindowId = SaveMenu_OpenMessageWindow(taskContext, progressMessageId, 0x40);
        slotSummary = &directoryBlock->payloadRecords[newPayloadIndex].slotSummary;
        SaveMenu_BuildSlotSummary(slotSummary, 4);
        SaveMenu_EncodeMainPayload(gSaveMenuSlotIoBuffer, SaveData_GetMainBlock());
        SaveData_PausePlayTime();
        if (SaveMenu_WriteEncodedMainPayload(taskContext, newPayloadIndex, gSaveMenuSlotIoBuffer, gSaveMenuBackupLockId) == 1) {
            SaveMenu_HandleWriteError(taskContext, &progressWindowId, newPayloadIndex);
            return 4;
        }
        if (SaveMenu_WriteDirectoryBlock(taskContext, directoryBlock, (latestDirectoryIndex + 1) & 1, gSaveMenuBackupLockId) == 1) {
            SaveMenu_HandleWriteError(taskContext, &progressWindowId, newPayloadIndex);
            return 4;
        }
        if (rewriteOriginalDirectoryPending != 0) {
            directoryBlock->directorySequence = 0;
            if (SaveMenu_WriteDirectoryBlock(taskContext, directoryBlock, latestDirectoryIndex, gSaveMenuBackupLockId) == 1) {
                SaveMenu_HandleWriteError(taskContext, &progressWindowId, newPayloadIndex);
                return 4;
            }
        }
        gSaveMenu->cachedSlotSummaries[selectedSlotIndex].slotSummary = *slotSummary;
        gSaveMenu->cachedSlotSummaries[selectedSlotIndex].summaryPresent = 1;
        SaveData_ResumePlayTime();
        gSaveMenu->w2c = 0;
        Obj_CloseAndDestroy(taskContext, &progressWindowId, 0);
        Text_SetPrimaryArgument(selectedSlotIndex + 1);
        SaveMenu_ShowMessageAndWait(taskContext, 0xcb86);
        SaveMenu_SetRememberedSlotIndex(selectedSlotIndex);
        SaveMenu_SetOperationStatus(0);
    }
}
