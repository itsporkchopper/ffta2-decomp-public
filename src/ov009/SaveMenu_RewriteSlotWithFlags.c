#include "types.h"

typedef struct { u8 pad[0xc]; void (*yieldCallback)(s32); } SaveMenuRewriteTaskContextView;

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
} SaveMenuSlotRewriteRuntimePrefixView;

extern SaveMenuSlotRewriteRuntimePrefixView *gSaveMenu;
extern u8 *gSaveMenuRewriteSourceBuffer;
extern u8 *gSaveMenuSlotIoBuffer;
extern u8 gSaveMenuBackupLockId[];

extern void Obj_ShowMessageAndWaitForClose(SaveMenuRewriteTaskContextView *, u32, u32, u32, u32, u32, u32);
extern s32 SaveMenu_GetRememberedSlotIndex(void);
extern s32 SaveMenu_GetMode(void);
extern s32 SaveMenu_SelectSlot(SaveMenuRewriteTaskContextView *taskContext, s32 mode, s32 initialSlotIndex);
extern s32 Obj_RunMessagePromptAndCompareChoice(void *, u32, u32, u32, u32, u32);
extern s32 SaveMenu_ReadDirectoryBlocks(SaveMenuRewriteTaskContextView *taskContext, void *directoryBlocksOut, void *backupLockIdAddress);
extern void SaveMenu_ShowTerminalMessage(SaveMenuRewriteTaskContextView *taskContext, u32 messageId);
extern s32 SaveMenu_GetLatestDirectoryIndex(void *directoryBlocks);
extern s32 SaveMenu_ValidateDirectoryBlock(void *directoryBlock, void *validationErrorOut);
extern void SaveMenu_HandleSlotReadError(SaveMenuRewriteTaskContextView *taskContext, u32 *unusedMessageWindowIdInOut, s32 saveSlotIndex, u32 showTerminalMessage);
extern s32 SaveMenu_FindSlotPayloadIndex(void *directoryBlock, s32 saveSlotIndex);
extern void Text_SetPrimaryArgument(s32 argument);
extern s32 SaveMenu_ReadAndDecodeMainPayload(SaveMenuRewriteTaskContextView *taskContext, s32 payloadIndex, void *decodedPayloadOut, void *backupLockIdAddress);
extern s32 SaveMenu_WriteDirectoryBlock(SaveMenuRewriteTaskContextView *taskContext, void *directoryBlock, s32 directoryIndex, void *backupLockIdAddress);
extern void BitArray_Set(void *bitArray, u32 bitIndex, u32 value);
extern s32 SaveMenu_FindFreePayloadIndex(void *directoryBlock);
extern u32 SaveMenu_OpenMessageWindow(SaveMenuRewriteTaskContextView *taskContext, u32 messageId, u32 yPlacementOperand);
extern void SaveMenu_EncodeMainPayload(void *encodedPayloadOut, void *mainSaveBlock);
extern s32 SaveMenu_WriteEncodedMainPayload(SaveMenuRewriteTaskContextView *taskContext, s32 payloadIndex, void *encodedPayload, void *backupLockIdAddress);
extern void SaveMenu_HandleWriteError(SaveMenuRewriteTaskContextView *taskContext, u32 *messageWindowIdInOut, s32 k);
extern void Obj_CloseAndDestroy(SaveMenuRewriteTaskContextView *taskContext, void *windowIdInOut, u32 skipCloseRequest);
extern void SaveMenu_ShowMessageAndWait(SaveMenuRewriteTaskContextView *taskContext, u32 messageId);
extern void SaveMenu_SetRememberedSlotIndex(s8 slotIndex);
extern void SaveMenu_SetOperationStatus(s32 status);

u32 SaveMenu_RewriteSlotWithFlags(SaveMenuRewriteTaskContextView *taskContext)
{
    s32 newPayloadIndex;
    s32 selectedSlotIndex;
    s32 existingPayloadIndex;
    s32 latestDirectoryIndex;
    s32 payloadReadResult;
    SaveDirectoryBlockView *directoryBlock;
    SaveDirectoryPayloadRecordView *newPayloadRecord;
    u32 directoryValidationError;
    u32 progressWindowId;
    u8 *decodedSourcePayload;

    Obj_ShowMessageAndWaitForClose(taskContext, 0xcb94, 0x40, 1, 0, 0, 0);
    selectedSlotIndex = SaveMenu_GetRememberedSlotIndex();
    for (;;) {
        selectedSlotIndex = SaveMenu_SelectSlot(taskContext, SaveMenu_GetMode(), selectedSlotIndex);
        if (selectedSlotIndex < 0) {
            if (Obj_RunMessagePromptAndCompareChoice(taskContext, 0xcb95, 0x40, 0, 0, 0) == 0) {
                taskContext->yieldCallback(8);
                return 0;
            }
            selectedSlotIndex = gSaveMenu->selectedSlotIndex;
            continue;
        }
        directoryBlock = gSaveMenu->directoryBlocks;
        if (SaveMenu_ReadDirectoryBlocks(taskContext, directoryBlock, gSaveMenuBackupLockId) == 1) {
            SaveMenu_ShowTerminalMessage(taskContext, 0x90ab);
            return 4;
        }
        latestDirectoryIndex = SaveMenu_GetLatestDirectoryIndex(directoryBlock);
        directoryBlock = &directoryBlock[latestDirectoryIndex];
        if (SaveMenu_ValidateDirectoryBlock(directoryBlock, &directoryValidationError) == 0) {
            SaveMenu_HandleSlotReadError(taskContext, &progressWindowId, selectedSlotIndex, 0);
            return 3;
        }
        existingPayloadIndex = SaveMenu_FindSlotPayloadIndex(directoryBlock, selectedSlotIndex);
        if (existingPayloadIndex >= 0) {
            Text_SetPrimaryArgument(selectedSlotIndex + 1);
            if (Obj_RunMessagePromptAndCompareChoice(taskContext, 0xcb85, 0x40, 0, 0, 0) != 0) {
                continue;
            }
            taskContext->yieldCallback(8);
        }
        payloadReadResult = SaveMenu_ReadAndDecodeMainPayload(taskContext, existingPayloadIndex, gSaveMenuRewriteSourceBuffer, gSaveMenuBackupLockId);
        if (payloadReadResult != 0) {
            if (payloadReadResult == 2 && existingPayloadIndex >= 0) {
                directoryBlock->payloadRecords[existingPayloadIndex].availableForWrite = 1;
                if (SaveMenu_WriteDirectoryBlock(taskContext, directoryBlock, latestDirectoryIndex, gSaveMenuBackupLockId) == 1) {
                    SaveMenu_ShowTerminalMessage(taskContext, 0x90a7);
                    return 4;
                }
            }
            SaveMenu_HandleSlotReadError(taskContext, &progressWindowId, selectedSlotIndex, payloadReadResult == 1);
            continue;
        }
        decodedSourcePayload = gSaveMenuRewriteSourceBuffer;
        BitArray_Set(decodedSourcePayload + 0x269c, 0xe, 1);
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
        gSaveMenu->w2c = 1;
        Text_SetPrimaryArgument(selectedSlotIndex + 1);
        progressWindowId = SaveMenu_OpenMessageWindow(taskContext, 0x90a5, 0x40);
        directoryBlock->payloadRecords[newPayloadIndex].slotSummary = directoryBlock->payloadRecords[existingPayloadIndex].slotSummary;
        directoryBlock->payloadRecords[newPayloadIndex].slotSummary.h1c |= 0x8000;
        SaveMenu_EncodeMainPayload(gSaveMenuSlotIoBuffer, decodedSourcePayload + 8);
        if (SaveMenu_WriteEncodedMainPayload(taskContext, newPayloadIndex, gSaveMenuSlotIoBuffer, gSaveMenuBackupLockId) == 1) {
            SaveMenu_HandleWriteError(taskContext, &progressWindowId, newPayloadIndex);
            return 4;
        }
        if (SaveMenu_WriteDirectoryBlock(taskContext, directoryBlock, (latestDirectoryIndex + 1) & 1, gSaveMenuBackupLockId) == 1) {
            SaveMenu_HandleWriteError(taskContext, &progressWindowId, newPayloadIndex);
            return 4;
        }
        gSaveMenu->cachedSlotSummaries[selectedSlotIndex].slotSummary = directoryBlock->payloadRecords[newPayloadIndex].slotSummary;
        gSaveMenu->cachedSlotSummaries[selectedSlotIndex].summaryPresent = 1;
        gSaveMenu->w2c = 0;
        Obj_CloseAndDestroy(taskContext, &progressWindowId, 0);
        Text_SetPrimaryArgument(selectedSlotIndex + 1);
        SaveMenu_ShowMessageAndWait(taskContext, 0xcb86);
        SaveMenu_SetRememberedSlotIndex(selectedSlotIndex);
        SaveMenu_SetOperationStatus(0);
        return 0;
    }
}
