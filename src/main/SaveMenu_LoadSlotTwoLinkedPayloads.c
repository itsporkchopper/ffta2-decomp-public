#include "save_data.h"

typedef struct { u8 pad[8]; u8 *workBuffer; } G;
extern G gSystemAgbCartridgeCompatibilityFlag;

extern BOOL SaveMenu_AllocateWorkBufferAndProbeBackup(u32 b);
extern s32 SaveMenu_ReadDirectoryBlocks(u32 task, u8 *directoryBlocksOut, u32 backupLockIdAddress);
extern s32 SaveMenu_GetLatestDirectoryIndex(u8 *directoryBlocks);
extern BOOL SaveMenu_ValidateDirectoryBlock(u8 *directoryBlock, s32 *err);
extern s32 SaveMenu_FindSlotPayloadIndex(u8 *directoryBlock, s32 saveSlotIndex);
extern s32 SaveMenu_ReadAndDecodeMainPayload(u32 task, u32 idx, u8 *buf, u32 backupLockIdAddress);
extern s32 SaveMenu_ReadAndDecodeSecondaryPayload(u32 task, u32 idx, u8 *buf, u32 backupLockIdAddress);
extern s32 SaveMenu_WriteDirectoryBlock(u32 task, u8 *directoryBlock, u32 n, u32 backupLockIdAddress);
extern SaveMainBlock *SaveData_GetMainBlock(void);
extern SaveSecondaryBlock *SaveData_GetSecondaryBlock(void);
extern void MI_CpuCopy8(void *a, void *b, u32 n);

BOOL SaveMenu_LoadSlotTwoLinkedPayloads(u32 task, u32 backupLockIdAddress)
{
    s32 latestDirectoryIndex;
    s32 idx;
    u8 *payloadEntry;
    u8 *g;
    if (SaveMenu_AllocateWorkBufferAndProbeBackup(backupLockIdAddress) == 0) return 1;
    g = gSystemAgbCartridgeCompatibilityFlag.workBuffer;
    if (SaveMenu_ReadDirectoryBlocks(task, g, backupLockIdAddress) == 1) return 1;
    latestDirectoryIndex = SaveMenu_GetLatestDirectoryIndex(g);
    g = g + latestDirectoryIndex * 0xdc;
    if (SaveMenu_ValidateDirectoryBlock(g, 0) == 0) return 1;
    idx = SaveMenu_FindSlotPayloadIndex(g, 2);
    if (idx < 0) return 1;
    payloadEntry = g + 0x2c + idx * 0x2c;
    if (SaveMenu_ReadAndDecodeMainPayload(task, idx, gSystemAgbCartridgeCompatibilityFlag.workBuffer + 0x1b8, backupLockIdAddress) != 0) return 1;
    idx = (s8)payloadEntry[7];
    if (idx < 0) return 1;
    if (SaveMenu_ReadAndDecodeSecondaryPayload(task, idx, gSystemAgbCartridgeCompatibilityFlag.workBuffer + 0x35c0, backupLockIdAddress) != 0) return 1;
    if ((s8)payloadEntry[0x26] != 2) return 1;
    MI_CpuCopy8(gSystemAgbCartridgeCompatibilityFlag.workBuffer + 0x1c0, SaveData_GetMainBlock(), sizeof(SaveMainBlock));
    MI_CpuCopy8(gSystemAgbCartridgeCompatibilityFlag.workBuffer + 0x1c8 + 0x3400, SaveData_GetSecondaryBlock(), sizeof(SaveSecondaryBlock));
    *(s8 *)(payloadEntry + 7) = -1;
    return SaveMenu_WriteDirectoryBlock(task, g, latestDirectoryIndex, backupLockIdAddress) == 1;
}
