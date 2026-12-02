#include "types.h"

typedef struct { u32 w[9]; } D;
typedef struct {
    u8 pad[4];
    u8 f4;
    u8 f5;
    s8 slotIndex;
    s8 f7;
    D d;
} SaveDirectoryEntry;
typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 pad8[2];
    s8 rememberedSlotIndex;
    u8 padb[0x2c - 0xb];
    SaveDirectoryEntry e[4];
} SaveDirectoryBlock;
typedef struct { u8 p[0xc]; void (*waitCallback)(s32); } SaveWriteTask;

extern s32 SaveMenu_ProbeBackupCapacity(s32 backupLockIdOut);
extern s32 SaveMenu_GetRememberedSlotIndex(void);
extern s32 SaveMenu_ReadDirectoryBlocks(void *self, void *directoryBlocksOut, s32 backupLockIdAddress);
extern s32 SaveMenu_GetLatestDirectoryIndex(void *directoryBlocks);
extern s32 SaveMenu_ValidateDirectoryBlock(SaveDirectoryBlock *directoryBlock, s32 *out);
extern s32 SaveMenu_FindSlotPayloadIndex(SaveDirectoryBlock *directoryBlock, s32 saveSlotIndex);
extern s32 SaveMenu_ReadAndDecodeMainPayload(void *self, s32 idx, void *buf, s32 backupLockIdAddress);
extern void BitArray_Set(void *bitArray, s32 i, s32 b);
extern u32 Rand_NextU32(s32 a);
extern s32 SaveMenu_FindFreePayloadIndex(SaveDirectoryBlock *directoryBlock);
extern void Text_SetPrimaryArgument(s32 primaryArgument);
extern s32 SaveWrite_ShowMessageWindow(void *self, s32 messageId, s32 yPlacementOperand);
extern void SaveMenu_EncodeMainPayload(void *encodedPayloadOut, void *src);
extern s32 SaveMenu_WriteEncodedMainPayload(void *self, s32 idx, void *encodedPayload, s32 backupLockIdAddress);
extern s32 SaveMenu_WriteDirectoryBlock(void *self, SaveDirectoryBlock *directoryBlock, s32 n, s32 backupLockIdAddress);
extern void Obj_CloseAndDestroy(void *self, s32 *windowIdAddress, s32 flag);
extern void SaveMenu_SetOperationStatus(s32 operationStatus);

#pragma opt_propagation off
s32 SaveWrite_WriteSlot(void *self, u8 *workBuffer, s32 backupLockIdAddress)
{
    s32 t;
    s32 messageWindow;
    s32 freePayloadIndex;
    s32 directoryIndex;
    s32 rememberedSlotIndex;
    s32 slotPayloadIndex;
    SaveDirectoryBlock *directoryBlock;
    u8 *mainPayload;
    SaveDirectoryEntry *newEntry;
    s32 entryOffset;

    if (SaveMenu_ProbeBackupCapacity(backupLockIdAddress) < 0) return 1;
    rememberedSlotIndex = SaveMenu_GetRememberedSlotIndex();
    if (SaveMenu_ReadDirectoryBlocks(self, workBuffer, backupLockIdAddress) == 1) return 1;
    directoryIndex = SaveMenu_GetLatestDirectoryIndex(workBuffer);
    directoryBlock = &((SaveDirectoryBlock *)workBuffer)[directoryIndex];
    if (SaveMenu_ValidateDirectoryBlock(directoryBlock, &t) == 0) return 1;
    slotPayloadIndex = SaveMenu_FindSlotPayloadIndex(directoryBlock, rememberedSlotIndex);
    mainPayload = workBuffer + 0x35c0;
    if (SaveMenu_ReadAndDecodeMainPayload(self, slotPayloadIndex, mainPayload, backupLockIdAddress) == 1) return 1;
    mainPayload += 8;
    BitArray_Set(mainPayload + 0x2694, 0x38, 1);
    mainPayload[0x2797] = Rand_NextU32(0) % 20;
    freePayloadIndex = SaveMenu_FindFreePayloadIndex(directoryBlock);
    if (slotPayloadIndex >= 0) {
        directoryBlock->e[slotPayloadIndex].f5 = 1;
    }
    entryOffset = 0x2c * freePayloadIndex;
    newEntry = (SaveDirectoryEntry *)((u8 *)directoryBlock->e + entryOffset);
    newEntry->f4 = 1;
    newEntry->f5 = 0;
    newEntry->slotIndex = rememberedSlotIndex;
    newEntry->f7 = -1;
    directoryBlock->f4 += 1;
    directoryBlock->rememberedSlotIndex = rememberedSlotIndex;
    Text_SetPrimaryArgument(rememberedSlotIndex + 1);
    messageWindow = SaveWrite_ShowMessageWindow(self, 0x90a5, 0x40);
    *(D *)((u8 *)directoryBlock + entryOffset + 0x34) = directoryBlock->e[slotPayloadIndex].d;
    SaveMenu_EncodeMainPayload(workBuffer + 0x1b8, mainPayload);
    if (SaveMenu_WriteEncodedMainPayload(self, freePayloadIndex, workBuffer + 0x1b8, backupLockIdAddress) == 1) {
        Obj_CloseAndDestroy(self, &messageWindow, 0);
        return 1;
    }
    if (SaveMenu_WriteDirectoryBlock(self, directoryBlock, (directoryIndex + 1) & 1, backupLockIdAddress) == 1) {
        Obj_CloseAndDestroy(self, &messageWindow, 0);
        return 1;
    }
    Obj_CloseAndDestroy(self, &messageWindow, 0);
    SaveMenu_SetOperationStatus(0);
    return 0;
}
#pragma opt_propagation reset
