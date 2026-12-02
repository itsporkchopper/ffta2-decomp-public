#include "types.h"

typedef struct {
    u8 firstOamSlot;
    u8 padding01[3];
    u32 entryBuffers[2];
    u8 bufferIndex;
    u8 entryCapacity;
    u8 entryCount;
    u8 padding0f;
    u32 auxiliaryBuffer;
    u8 auxiliaryWordCount;
    u8 padding15[3];
    u32 pendingTransfer;
} OamEffectStaging;

typedef struct {
    u32 words[2];
} OamEffectEntry;

OamEffectStaging *gOamEffectStagingPointerStorage;

extern void Mem_FreeThunk(u32 address);
extern void MI_CpuFill8(u32 address, u32 value, u32 size);
extern u32 Mem_AllocSigned(s32 heapId, u32 size);
extern void TransferQueue_Push(s32 transferType, u32 destination, u32 source, u32 size);

void Oam_ReleaseEffectStaging(void)
{
    u8 i;
    if (gOamEffectStagingPointerStorage == 0) {
        return;
    }
    i = 0;
    goto cond;
body:
    if (gOamEffectStagingPointerStorage->entryBuffers[i] != 0) {
        Mem_FreeThunk(gOamEffectStagingPointerStorage->entryBuffers[i]);
    }
    i = i + 1;
cond:
    if (i < 2) goto body;
    if (gOamEffectStagingPointerStorage->auxiliaryBuffer != 0) {
        Mem_FreeThunk(gOamEffectStagingPointerStorage->auxiliaryBuffer);
    }
    Mem_FreeThunk((u32)gOamEffectStagingPointerStorage);
    gOamEffectStagingPointerStorage = 0;
}

void Oam_ClearEffectBuffer(s32 bufferIndex)
{
    MI_CpuFill8(gOamEffectStagingPointerStorage->entryBuffers[bufferIndex], 0xc0, gOamEffectStagingPointerStorage->entryCapacity << 3);
}

void Oam_ClearEffectAuxiliaryBuffer(void)
{
    MI_CpuFill8(gOamEffectStagingPointerStorage->auxiliaryBuffer, 0, gOamEffectStagingPointerStorage->auxiliaryWordCount << 2);
}

void Oam_InitializeEffectStaging(u8 firstOamSlot, u8 entryCapacity)
{
    Oam_ReleaseEffectStaging();
    gOamEffectStagingPointerStorage = (OamEffectStaging *)Mem_AllocSigned(4, 0x1c);
    gOamEffectStagingPointerStorage->firstOamSlot = firstOamSlot;
    gOamEffectStagingPointerStorage->entryCapacity = entryCapacity;
    gOamEffectStagingPointerStorage->entryCount = 0;
    gOamEffectStagingPointerStorage->entryBuffers[0] = Mem_AllocSigned(4, gOamEffectStagingPointerStorage->entryCapacity << 3);
    Oam_ClearEffectBuffer(0);
    gOamEffectStagingPointerStorage->entryBuffers[1] = Mem_AllocSigned(4, gOamEffectStagingPointerStorage->entryCapacity << 3);
    Oam_ClearEffectBuffer(1);
    gOamEffectStagingPointerStorage->bufferIndex = 0;
    gOamEffectStagingPointerStorage->auxiliaryWordCount = gOamEffectStagingPointerStorage->entryCapacity >> 2;
    gOamEffectStagingPointerStorage->auxiliaryBuffer = Mem_AllocSigned(4, gOamEffectStagingPointerStorage->auxiliaryWordCount << 2);
    Oam_ClearEffectAuxiliaryBuffer();
    gOamEffectStagingPointerStorage->pendingTransfer = 1;
}

void Oam_ReleaseEffectStagingThunk(void)
{
    Oam_ReleaseEffectStaging();
}

void Oam_QueueEffectBufferAndSwap(void)
{
    if (gOamEffectStagingPointerStorage->pendingTransfer == 0) {
        return;
    }
    if (gOamEffectStagingPointerStorage->entryCount == 0) {
        gOamEffectStagingPointerStorage->pendingTransfer = 0;
    }
    TransferQueue_Push(0x12, gOamEffectStagingPointerStorage->firstOamSlot << 3, gOamEffectStagingPointerStorage->entryBuffers[gOamEffectStagingPointerStorage->bufferIndex], gOamEffectStagingPointerStorage->entryCapacity << 3);
    gOamEffectStagingPointerStorage->bufferIndex++;
    if (gOamEffectStagingPointerStorage->bufferIndex >= 2) {
        gOamEffectStagingPointerStorage->bufferIndex = 0;
    }
    gOamEffectStagingPointerStorage->entryCount = 0;
    Oam_ClearEffectBuffer(gOamEffectStagingPointerStorage->bufferIndex);
    Oam_ClearEffectAuxiliaryBuffer();
}

void Oam_AppendEffectEntry(OamEffectEntry *entry)
{
    OamEffectStaging *g = gOamEffectStagingPointerStorage;
    u8 i = g->entryCount;
    OamEffectEntry *tab;
    if (i + 1 >= g->entryCapacity) {
        return;
    }
    tab = (OamEffectEntry *)g->entryBuffers[g->bufferIndex];
    tab[i] = *entry;
    g->entryCount++;
    gOamEffectStagingPointerStorage->pendingTransfer = 1;
}

u8 Oam_SetEffectAffineParameters(s32 *inverseScaleRotationMatrixFx12)
{
    u16 *t = (u16 *)gOamEffectStagingPointerStorage->entryBuffers[gOamEffectStagingPointerStorage->bufferIndex];
    t[3] = inverseScaleRotationMatrixFx12[0] >> 4;
    t[7] = inverseScaleRotationMatrixFx12[1] >> 4;
    t[11] = inverseScaleRotationMatrixFx12[2] >> 4;
    t[15] = inverseScaleRotationMatrixFx12[3] >> 4;
    return gOamEffectStagingPointerStorage->firstOamSlot >> 2;
}
