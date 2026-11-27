#include "types.h"

typedef struct EfxPoolMappedSequenceHandleBits {
    u32 slotIndex : 6;
    u32 handleGeneration : 22;
    u32 handleType : 4;
} EfxPoolMappedSequenceHandleBits;

typedef struct EfxPoolMappedSequenceEntryView {
    u32 handle;
    u32 resourceGroup;
    u8 *instance;
    u32 pad[2];
    u16 resourceId;
    u8 b16;
    u8 b17;
    struct EfxPoolMappedSequenceEntryView *next;
    struct EfxPoolMappedSequenceEntryView *prev;
    u32 pad2[2];
} EfxPoolMappedSequenceEntryView;

typedef struct {
    EfxPoolMappedSequenceEntryView entries[16];
    EfxPoolMappedSequenceEntryView *activeHead;
    EfxPoolMappedSequenceEntryView *activeTail;
    EfxPoolMappedSequenceEntryView *freeHead;
} EfxPoolMappedSequencePoolPrefixView;

extern EfxPoolMappedSequencePoolPrefixView gEfxPoolEntryAndLoadStatePrefix;
extern s8 gEfxPoolSequenceMapSelectors[];
extern s8 gEfxPoolMappedSequenceIds[];
extern void MI_CpuCopy8(void *, void *, u32);
extern void Mem_SetAllocMode(u32);
extern void Mem_ResetAllocMode(void);
extern void Efx_SetNewSpriteTextureXFlipEnabled(u32);
extern s32 Efx_StartInstanceSequence(u8 *, s32);

static inline EfxPoolMappedSequenceEntryView *find(u32 handle)
{
    EfxPoolMappedSequenceEntryView *entry;
    EfxPoolMappedSequenceHandleBits *handleBits = (EfxPoolMappedSequenceHandleBits *)&handle;
    if (handleBits->slotIndex >= 16) {
        entry = 0;
    } else {
        entry = &gEfxPoolEntryAndLoadStatePrefix.entries[handleBits->slotIndex];
        if (entry->handle != handle) {
            entry = 0;
        }
    }
    return entry;
}

u32 EfxPool_StartMappedSequenceWithInitialData(u32 handle, s32 sequenceMapIndex, u8 primaryBattleSlot, void *initialData, u32 initialDataByteCount, u32 spriteTextureXFlipEnabled)
{
    EfxPoolMappedSequenceEntryView *entry;
    s32 sequenceMapRowIndex;
    s32 mappedSequenceSelector;
    s8 *mappingRow;

    if (sequenceMapIndex <= 0) {
        return 0;
    }
    if (sequenceMapIndex >= 11) {
        return 0;
    }
    entry = find(handle);
    if (entry == 0) {
        return 0;
    }
    if (entry->instance == 0) {
        return 0;
    }
    entry->instance[8] = primaryBattleSlot;
    MI_CpuCopy8(initialData, entry->instance + 0x10, initialDataByteCount);
    entry->instance[0x1ef] = initialDataByteCount;
    mappingRow = gEfxPoolSequenceMapSelectors + (entry->resourceId - 0x176) * 9;
    sequenceMapRowIndex = mappingRow[entry->instance[0x1f0]];
    if (sequenceMapRowIndex == -1) {
        return 0;
    }
    mappingRow = gEfxPoolMappedSequenceIds + sequenceMapRowIndex * 7;
    mappedSequenceSelector = mappingRow[sequenceMapIndex];
    if (mappedSequenceSelector == -1) {
        return 0;
    }
    Mem_SetAllocMode(5);
    Efx_SetNewSpriteTextureXFlipEnabled(spriteTextureXFlipEnabled);
    if (Efx_StartInstanceSequence(entry->instance, mappedSequenceSelector) == 0) {
        Efx_SetNewSpriteTextureXFlipEnabled(0);
        Mem_ResetAllocMode();
        return 0;
    }
    Efx_SetNewSpriteTextureXFlipEnabled(0);
    Mem_ResetAllocMode();
    return 1;
}
