#include "types.h"

typedef struct {
    u8 pad[7];
    s8 linkedPayloadIndex;
    u8 pad8[0x26 - 8];
    s8 b26;
    u8 pad27[0x2c - 0x27];
} TitleSaveSlotAccess;

typedef struct {
    u8 pad[0x2c];
    TitleSaveSlotAccess slots[4];
    u8 padend[0xdc - 0x2c - 4 * 0x2c];
} TitleSaveDirectoryAccess;

extern s32 SaveMenu_AllocateWorkBufferAndProbeBackup(void *a);
extern void *SaveMenu_GetWorkBuffer(void);
extern s32 SaveMenu_ReadDirectoryBlocks(void *a, void *b, void *c);
extern s32 SaveMenu_GetLatestDirectoryIndex(void *a);
extern s32 SaveMenu_ValidateDirectoryBlock(void *a, u32 b);
extern s32 SaveMenu_FindSlotPayloadIndex(void *a, u32 b);
extern s32 SaveMenu_ReadAndDecodeMainPayload(void *a, void *b, void *c, void *d);
extern s32 SaveMenu_ReadAndDecodeSecondaryPayload(void *a, void *b, void *c, void *d);

u32 Title_CheckLinkedSavePayloads(void *scene, void *ioState)
{
    u8 *saveWorkBuffer;
    TitleSaveDirectoryAccess *directory;
    TitleSaveSlotAccess *slotRecord;
    s32 i;

    if (SaveMenu_AllocateWorkBufferAndProbeBackup(ioState) == 0) {
        return 1;
    }
    saveWorkBuffer = SaveMenu_GetWorkBuffer();
    if (SaveMenu_ReadDirectoryBlocks(scene, saveWorkBuffer, ioState) == 1) {
        return 1;
    }
    directory = (TitleSaveDirectoryAccess *)saveWorkBuffer + SaveMenu_GetLatestDirectoryIndex(saveWorkBuffer);
    if (SaveMenu_ValidateDirectoryBlock(directory, 0) == 0) {
        return 1;
    }
    i = SaveMenu_FindSlotPayloadIndex(directory, 2);
    if (i < 0) {
        return 1;
    }
    slotRecord = &directory->slots[i];
    if (SaveMenu_ReadAndDecodeMainPayload(scene, i, saveWorkBuffer + 0x1b8, ioState) != 0) {
        return 1;
    }
    if (slotRecord->linkedPayloadIndex < 0) {
        return 1;
    }
    if (SaveMenu_ReadAndDecodeSecondaryPayload(scene, slotRecord->linkedPayloadIndex, saveWorkBuffer + 0x35c0, ioState) != 0) {
        return 1;
    }
    if (slotRecord->b26 != 2) {
        return 1;
    }
    return 0;
}
