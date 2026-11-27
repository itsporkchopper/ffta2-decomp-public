#include "types.h"
typedef struct {
    u8 pad0[0x1b4];
    u32 f1b4, f1b8, f1bc;
    u8 pad1[4];
    u8 colorModulationRed, colorModulationGreen, colorModulationBlue, colorModulationAlpha;
    u8 pad2[8];
    u32 resourceGroupAddress;
    u8 pad3[0x18];
    u8 releaseOnSequenceCompletion : 1;
    u8 b1ec_rest : 7;
    u8 playbackState, b1ee, attachmentCount, sequenceResourceIndex;
    u8 pad4[1];
    u16 h1f2;
    u8 pad5[0x10];
    u32 attachmentSignalCallbackAddress, attachmentSignalArgument;
    u8 pad6[8];
    u32 drawTransformMatrixAddress, spriteAlphaMultiplierAddress;
} EfxCommonInstanceInitializationView;
typedef struct { u32 handle, b, instanceAddress; } EfxCommonHandleEntryPrefix;
typedef struct { u8 typeIndex; u8 p1[3]; u16 resourceGroupId; u8 rest[0x246]; } EfxCommonResourceGroupQueryCarrier;
typedef struct { u8 typeIndex; u8 b1; u8 p[2]; u32 handle; u8 rest[0x224]; } EfxCommonInstancePrototype;
extern struct {
    u8 pad[0x200];
    u32 handleCounter;
} gEfxCommonFirstHandleKey;
extern void MI_CpuFill8(void *, u32, u32);
extern u32 Efx_FindResourceGroup(void *);
extern EfxCommonInstanceInitializationView *Efx_CreateInstance(void *);
extern EfxCommonHandleEntryPrefix *EfxCommon_AcquireHandleEntry(u32);
extern void Efx_ReleaseInstance(void *);

u32 EfxCommon_CreateInstanceHandle(u32 sequenceResourceIndex, u32 drawTransformMatrixAddress, u32 spriteAlphaMultiplierAddress)
{
    EfxCommonInstancePrototype instancePrototype;
    EfxCommonResourceGroupQueryCarrier resourceGroupQuery;
    EfxCommonInstanceInitializationView *instance;
    u32 resourceGroupAddress;
    EfxCommonHandleEntryPrefix *handleEntry;
    MI_CpuFill8(&instancePrototype, 0, 0x22c);
    instancePrototype.typeIndex = 2;
    instancePrototype.b1 = 1;
    instancePrototype.handle = (++gEfxCommonFirstHandleKey.handleCounter & 0x0fffffff) | 0x20000000;
    resourceGroupQuery.typeIndex = 2;
    for (;;) {
        resourceGroupQuery.resourceGroupId = 0;
        resourceGroupAddress = Efx_FindResourceGroup(&resourceGroupQuery);
        if (resourceGroupAddress != 0) break;
        sequenceResourceIndex = 0;
    }
    instance = Efx_CreateInstance(&instancePrototype);
    if (instance == 0) goto fail;
    handleEntry = EfxCommon_AcquireHandleEntry(sequenceResourceIndex);
    if (handleEntry == 0) {
        Efx_ReleaseInstance(instance);
        goto fail;
    }
    handleEntry->instanceAddress = (u32)instance;
    handleEntry->handle = instancePrototype.handle;
    handleEntry->b = 0;
    ((u8 *)handleEntry)[0xc] = sequenceResourceIndex;
    instance->attachmentCount = 0;
    instance->f1b4 = 0x1000;
    instance->f1b8 = 0x1000;
    instance->f1bc = 0x1000;
    instance->colorModulationRed = 0x1f;
    instance->colorModulationGreen = 0x1f;
    instance->colorModulationBlue = 0x1f;
    instance->colorModulationAlpha = 0x1f;
    instance->resourceGroupAddress = resourceGroupAddress;
    instance->playbackState = 2;
    instance->b1ee = 1;
    instance->releaseOnSequenceCompletion = 1;
    instance->h1f2 |= 0x100;
    instance->sequenceResourceIndex = sequenceResourceIndex;
    instance->attachmentSignalCallbackAddress = 0;
    instance->attachmentSignalArgument = 0;
    instance->drawTransformMatrixAddress = drawTransformMatrixAddress;
    instance->spriteAlphaMultiplierAddress = spriteAlphaMultiplierAddress;
    return handleEntry->handle;
fail:
    return 0;
}
