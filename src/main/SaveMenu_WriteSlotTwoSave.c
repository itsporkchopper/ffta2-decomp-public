#include "save_data.h"

typedef struct SaveMenuTaskView { u8 pad[0xc]; void (*f0c)(u32); } SaveMenuTaskView;
typedef struct SaveDirectoryPayloadEntry { u8 pad[4]; u8 inUse; u8 superseded; u8 saveSlotIndex; u8 secondaryPayloadIndex; u8 pad2[0x24]; } SaveDirectoryPayloadEntry;
typedef struct SaveDirectoryBlockView { u8 pad0[4]; s32 writeCounter; u8 pad8[0x24]; SaveDirectoryPayloadEntry payloadEntries[1]; } SaveDirectoryBlockView;

extern s32 SaveMenu_AllocateWorkBufferAndProbeBackup(u32 *p);
extern u8 *SaveMenu_GetWorkBuffer(void);
extern s32 SaveMenu_ReadDirectoryBlocks(SaveMenuTaskView *task, u8 *directoryBlocksOut, u32 *backupLockIdAddress);
extern s32 SaveMenu_GetLatestDirectoryIndex(u8 *directoryBlocks);
extern s32 SaveMenu_ValidateDirectoryBlock(SaveDirectoryBlockView *directoryBlock, u32 *err);
extern void SaveMenu_InitializeDirectoryBlock(SaveDirectoryBlockView *directoryBlock, s32 saveSlotIndex, s32 secondaryPayloadIndex);
extern s32 SaveMenu_FindSlotPayloadIndex(SaveDirectoryBlockView *directoryBlock, s32 saveSlotIndex);
extern s32 SaveMenu_FindFreePayloadIndex(SaveDirectoryBlockView *directoryBlock);
extern u32 Obj_ShowMessageWindowAndWaitOpen(SaveMenuTaskView *task, u32 messageId, u32 yPlacementOperand);
extern void SaveMenu_BuildSlotSummary(u8 *summaryOut, s32 n);
extern SaveMainBlock *SaveData_GetMainBlock(void);
extern SaveSecondaryBlock *SaveData_GetSecondaryBlock(void);
extern void SaveMenu_EncodeMainPayload(u8 *encodedPayloadOut, SaveMainBlock *src);
extern void SaveMenu_BuildEncodedSecondaryBlock(u8 *block, SaveSecondaryBlock *src);
extern s32 SaveMenu_WriteEncodedMainPayload(SaveMenuTaskView *task, s32 i, u8 *encodedPayload, u32 *backupLockIdAddress);
extern s32 SaveMenu_WriteSlotDataBlock(SaveMenuTaskView *task, s32 i, u8 *payloadBuffer, u32 *backupLockIdAddress);
extern s32 SaveMenu_WriteDirectoryBlock(SaveMenuTaskView *task, SaveDirectoryBlockView *directoryBlock, s32 i, u32 *backupLockIdAddress);
extern void Obj_CloseAndDestroy(SaveMenuTaskView *task, u32 *windowIdAddress, u32 flag);
extern void SaveMenu_SetOperationStatus(s32);

#pragma opt_lifetimes off
s32 SaveMenu_WriteSlotTwoSave(SaveMenuTaskView *task, u32 *backupLockIdAddress)
{
    u32 validationError;
    u32 messageWindowHandle;
    s32 payloadIndex;
    s32 latestDirectoryIndex;
    s32 rewriteDirectoryBlock;
    SaveDirectoryBlockView *directoryBlock;
    u8 *saveMenuWorkBuffer;
    s32 previousPayloadIndex;
    SaveDirectoryPayloadEntry *payloadEntry;

    if (SaveMenu_AllocateWorkBufferAndProbeBackup(backupLockIdAddress) == 0) return 1;
    saveMenuWorkBuffer = SaveMenu_GetWorkBuffer();
    if (SaveMenu_ReadDirectoryBlocks(task, saveMenuWorkBuffer, backupLockIdAddress) == 1) return 1;
    rewriteDirectoryBlock = 0;
    latestDirectoryIndex = SaveMenu_GetLatestDirectoryIndex(saveMenuWorkBuffer);
    directoryBlock = (SaveDirectoryBlockView *)(saveMenuWorkBuffer + latestDirectoryIndex * 0xdc);
    if (SaveMenu_ValidateDirectoryBlock(directoryBlock, &validationError) == 0) {
        SaveMenu_InitializeDirectoryBlock(directoryBlock, 2, latestDirectoryIndex);
        payloadIndex = rewriteDirectoryBlock;
        rewriteDirectoryBlock = 1;
    } else {
        previousPayloadIndex = SaveMenu_FindSlotPayloadIndex(directoryBlock, 2);
        payloadIndex = SaveMenu_FindFreePayloadIndex(directoryBlock);
        if (previousPayloadIndex >= 0) directoryBlock->payloadEntries[previousPayloadIndex].superseded = 1;
        payloadEntry = &((SaveDirectoryPayloadEntry *)((u8 *)directoryBlock + 0x2c))[payloadIndex];
        payloadEntry->inUse = 1;
        payloadEntry->superseded = 0;
        payloadEntry->saveSlotIndex = 2;
        payloadEntry->secondaryPayloadIndex = latestDirectoryIndex;
        directoryBlock->writeCounter += 1;
        if (directoryBlock->writeCounter == 0) {
            rewriteDirectoryBlock = 1;
            directoryBlock->writeCounter = 1;
        }
    }
    messageWindowHandle = Obj_ShowMessageWindowAndWaitOpen(task, 0x90a5, 0x48);
    SaveMenu_BuildSlotSummary((u8 *)directoryBlock + 0x34 + payloadIndex * 0x2c, 2);
    SaveMenu_EncodeMainPayload(saveMenuWorkBuffer + 0x1b8, SaveData_GetMainBlock());
    SaveMenu_BuildEncodedSecondaryBlock(saveMenuWorkBuffer + 0x35c0, SaveData_GetSecondaryBlock());
    if (SaveMenu_WriteEncodedMainPayload(task, payloadIndex, saveMenuWorkBuffer + 0x1b8, backupLockIdAddress) == 1) {
        Obj_CloseAndDestroy(task, &messageWindowHandle, 0);
        return 1;
    }
    if (SaveMenu_WriteSlotDataBlock(task, latestDirectoryIndex, saveMenuWorkBuffer + 0x35c0, backupLockIdAddress) == 1) {
        Obj_CloseAndDestroy(task, &messageWindowHandle, 0);
        return 1;
    }
    if (SaveMenu_WriteDirectoryBlock(task, directoryBlock, (latestDirectoryIndex + 1) & 1, backupLockIdAddress) == 1) {
        Obj_CloseAndDestroy(task, &messageWindowHandle, 0);
        return 1;
    }
    if (rewriteDirectoryBlock != 0) {
        payloadIndex = 0;
        directoryBlock->writeCounter = payloadIndex;
        if (SaveMenu_WriteDirectoryBlock(task, directoryBlock, latestDirectoryIndex, backupLockIdAddress) == 1) {
            Obj_CloseAndDestroy(task, &messageWindowHandle, payloadIndex);
            return 1;
        }
    }
    Obj_CloseAndDestroy(task, &messageWindowHandle, 0);
    SaveMenu_SetOperationStatus(0);
    return 0;
}
