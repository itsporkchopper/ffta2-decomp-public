#include "types.h"

typedef struct {
    u8 pad0[8];
    u8 primaryAttachmentSlotCode;
    u8 pad9[0x1b4 - 9];
    s32 f1b4, f1b8, f1bc;
    u8 pad1c0[4];
    u8 colorModulationRed, colorModulationGreen, colorModulationBlue, colorModulationAlpha;
    u8 pad1c8[8];
    u32 resourceGroup;
    u8 pad1d4[0x1ec - 0x1d4];
    u8 f1ec_0 : 1;
    u8 playbackState;
    u8 f1ee;
    u8 initialDataSize;
    u8 sequenceResourceIndex;
    u8 pad1f1;
    u16 nib : 4;
    u16 mid : 4;
    u16 b8 : 1;
    u8 pad1f4[0x204 - 0x1f4];
    u32 attachmentSignalCallbackAddress, attachmentSignalArgument;
    u8 pad20c[8];
    u32 drawTransformMatrixAddress, spriteAlphaMultiplierAddress;
} EfxInstanceAccess;

typedef struct {
    u32 handle;
    u32 resourceId;
    u32 resourceGroup;
    EfxInstanceAccess *instance;
    u8 pad10[8];
    s8 state;
    u8 pad19[3];
} EfxMapEntryAccess;

typedef struct {
    u8 typeIndex;
    u8 b;
    u8 pad2[2];
    u32 handle;
    u8 rest[0x22c - 8];
} EfxInstancePrototype;

extern EfxMapEntryAccess gEfxMapHandleEntries[8];
extern void Efx_SetTextureResourceHeapId(u32);
extern void Mem_SetAllocMode(u32);
extern void Efx_ResetTextureResourceHeapSelection(void);
extern void Mem_ResetAllocMode(void);
extern void MI_CpuFill8(void *, u32, u32);
extern void MI_CpuCopy8(void *, void *, u32);
extern EfxInstanceAccess *Efx_CreateInstance(EfxInstancePrototype *);

#pragma opt_strength_reduction off
u32 EfxMap_CreateInstance(u8 primaryAttachmentSlotCode, void *initialData, s32 initialDataSize, u32 handle)
{
    s32 entryIndex;
    EfxInstanceAccess *instance;
    EfxMapEntryAccess *entry;
    EfxInstancePrototype instancePrototype;

    Efx_SetTextureResourceHeapId(2);
    Mem_SetAllocMode(4);
    entryIndex = 0;
    goto c;
bd:
    entry = &gEfxMapHandleEntries[entryIndex];
    if (entry->handle == 0) {
        Efx_ResetTextureResourceHeapSelection();
        Mem_ResetAllocMode();
        return 0;
    }
    if (entry->handle == handle) goto found;
    entryIndex++;
c:
    if (entryIndex < 8) goto bd;
found:
    if (entryIndex == 8) {
        Efx_ResetTextureResourceHeapSelection();
        Mem_ResetAllocMode();
        return 0;
    }
    if (entry->state < 5) {
        Efx_ResetTextureResourceHeapSelection();
        Mem_ResetAllocMode();
        return 0;
    }
    MI_CpuFill8(&instancePrototype, 0, 0x22c);
    instancePrototype.typeIndex = 3;
    instancePrototype.b = 1;
    instancePrototype.handle = handle;
    instance = Efx_CreateInstance(&instancePrototype);
    if (instance != 0) {
    entry->instance = instance;
    entry->state = 6;
    instance->primaryAttachmentSlotCode = primaryAttachmentSlotCode;
    if (initialDataSize > 0) MI_CpuCopy8(initialData, (u8 *)instance + 0x10, initialDataSize);
    instance->initialDataSize = initialDataSize;
    instance->f1b4 = 0x1000;
    instance->f1b8 = 0x1000;
    instance->f1bc = 0x1000;
    instance->colorModulationRed = 0x1f;
    instance->colorModulationGreen = 0x1f;
    instance->colorModulationBlue = 0x1f;
    instance->colorModulationAlpha = 0x1f;
    instance->resourceGroup = entry->resourceGroup;
    instance->playbackState = 2;
    instance->f1ee = 1;
    instance->f1ec_0 = 1;
    instance->b8 = 1;
    instance->sequenceResourceIndex = 1;
    instance->attachmentSignalCallbackAddress = 0;
    instance->attachmentSignalArgument = 0;
    instance->drawTransformMatrixAddress = 0;
    instance->spriteAlphaMultiplierAddress = 0;
    Efx_ResetTextureResourceHeapSelection();
    Mem_ResetAllocMode();
    return entry->handle;
    }
    Efx_ResetTextureResourceHeapSelection();
    Mem_ResetAllocMode();
    return 0;
}
