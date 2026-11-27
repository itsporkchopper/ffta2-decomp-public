#include "types.h"

typedef struct {
    u8 typeIndex;
    u8 b1;
    u8 pad2[2];
    u32 handle;
    u8 pad8[0x1b4 - 8];
    u32 w1b4;
    u32 w1b8;
    u32 w1bc;
    u8 pad1c0[4];
    u8 colorModulationRed;
    u8 colorModulationGreen;
    u8 colorModulationBlue;
    u8 colorModulationAlpha;
    u8 pad1c8[8];
    u32 resourceGroup;
    u8 pad1d4[0x1ec - 0x1d4];
    u8 releaseOnSequenceCompletion : 1;
    u8 pad1ec : 7;
    u8 pad1ed[0x22c - 0x1ed];
} EfxInstanceAccess;

typedef struct {
    u32 handle;
    u32 f4;
    EfxInstanceAccess *instance;
    u8 sequenceResourceIndex;
} EfxCommonEntryAccess;

typedef struct {
    u8 typeIndex;
    u8 pad1;
    u16 pad2;
    u16 resourceId;
    u8 pad6[0x24c - 6];
} EfxResourceGroupQueryAccess;

extern struct {
    u8 handleEntryStorage[0x200];
    s32 handleCounter;
} gEfxCommonFirstHandleKey;

extern void Mem_SetAllocMode(u32);
extern void Mem_ResetAllocMode(void);
extern void MI_CpuFill8(void *, u32, u32);
extern void MI_CpuCopy8(void *, void *, u32);
extern u32 Efx_FindResourceGroup(void *);
extern EfxInstanceAccess *Efx_CreateInstance(void *);
extern void Efx_ReleaseInstance(void *);
extern EfxCommonEntryAccess *EfxCommon_AcquireHandleEntry(u32);

u32 EfxCommon_CreateInstance(u8 primaryAttachmentSlotCode, void *initialData, u32 initialDataByteCount, u8 sequenceResourceIndex)
{
    EfxInstanceAccess *instance;
    EfxCommonEntryAccess *entry;
    u32 resourceGroup;
    EfxInstanceAccess prototype;
    EfxResourceGroupQueryAccess groupQuery;

    Mem_SetAllocMode(6);
    MI_CpuFill8(&prototype, 0, 0x22c);
    prototype.typeIndex = 2;
    prototype.b1 = 1;
    gEfxCommonFirstHandleKey.handleCounter = gEfxCommonFirstHandleKey.handleCounter + 1;
    prototype.handle = (gEfxCommonFirstHandleKey.handleCounter & 0x0fffffff) | 0x20000000;
    groupQuery.typeIndex = 2;
    for (;;) {
        groupQuery.resourceId = 0;
        resourceGroup = Efx_FindResourceGroup(&groupQuery);
        if (resourceGroup != 0) break;
        sequenceResourceIndex = 0;
    }
    instance = Efx_CreateInstance(&prototype);
    if (instance == 0) goto fail;
    entry = EfxCommon_AcquireHandleEntry(sequenceResourceIndex);
    if (entry == 0) {
        Efx_ReleaseInstance(instance);
        goto fail;
    }
    entry->instance = instance;
    entry->handle = prototype.handle;
    entry->f4 = 0;
    entry->sequenceResourceIndex = sequenceResourceIndex;
    *(u8 *)((u8 *)instance + 8) = primaryAttachmentSlotCode;
    if (initialData == 0) {
        *(u8 *)((u8 *)instance + 0x10) = primaryAttachmentSlotCode;
        initialDataByteCount = 1;
    } else {
        MI_CpuCopy8(initialData, (u8 *)instance + 0x10, initialDataByteCount);
    }
    *(u8 *)((u8 *)instance + 0x1ef) = initialDataByteCount;
    instance->w1b4 = 0x1000;
    instance->w1b8 = 0x1000;
    instance->w1bc = 0x1000;
    instance->colorModulationRed = 0x1f;
    instance->colorModulationGreen = 0x1f;
    instance->colorModulationBlue = 0x1f;
    instance->colorModulationAlpha = 0x1f;
    instance->resourceGroup = resourceGroup;
    *(u8 *)((u8 *)instance + 0x1ed) = 2;
    *(u8 *)((u8 *)instance + 0x1ee) = 1;
    instance->releaseOnSequenceCompletion = 1;
    *(u16 *)((u8 *)instance + 0x1f2) |= 0x100;
    *(u8 *)((u8 *)instance + 0x1f0) = sequenceResourceIndex;
    *(u32 *)((u8 *)instance + 0x204) = 0;
    *(u32 *)((u8 *)instance + 0x208) = 0;
    *(u32 *)((u8 *)instance + 0x214) = 0;
    *(u32 *)((u8 *)instance + 0x218) = 0;
    Mem_ResetAllocMode();
    return entry->handle;
fail:
    Mem_ResetAllocMode();
    return 0;
}
