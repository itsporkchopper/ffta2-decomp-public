#include "types.h"

typedef struct T { u8 pad[4]; } T;
typedef struct O {
    u8 type;
    u8 pad0[3];
    u32 handle;
    u8 pad1[0x38 - 8];
    u8 f38[8];
    T *sequenceContext;
    u8 pad2[0x1d0 - 0x44];
    u8 *resourceGroup;
    u8 pad3[0x22c - 0x1d4];
} O;
extern void *gEfxCurrentResourceGroup;
extern void *gEfxCurrentInstance;
extern void *data_02128f1c;
extern void *data_02128f34;
extern void *data_02128b64;
extern void *data_02128b84;
extern void *data_02128b74;
extern void *gEfxCurrentTransformList;
extern void *gEfxCurrentSequenceSlots;
extern void *data_02128b80;
extern O *Efx_FindInstance(O *k);
extern void Efx_CopyInstanceStateToContext(O *o);
extern u32 EfxSequence_IsTagActive(T *t, u32 b);

u32 Efx_IsHandleSequenceActive(u32 handle, u32 selector)
{
    O prototype;
    O *instance;
    T *sequenceContext;
    u8 *resourceGroup;
    prototype.type = (handle >> 28) & 0xf;
    prototype.handle = handle;
    instance = Efx_FindInstance(&prototype);
    if (instance == 0) return 0;
    sequenceContext = instance->sequenceContext;
    if (sequenceContext == 0) return 0;
    resourceGroup = instance->resourceGroup;
    data_02128f1c = resourceGroup + 0x10;
    data_02128f34 = resourceGroup + 0x1c;
    data_02128b64 = resourceGroup + 0x220;
    data_02128b84 = resourceGroup + 0x224;
    data_02128b74 = resourceGroup + 0x228;
    gEfxCurrentResourceGroup = resourceGroup;
    gEfxCurrentTransformList = (u8 *)instance + 0x38;
    gEfxCurrentSequenceSlots = (u8 *)instance + 0x40;
    data_02128b80 = (u8 *)instance + 0x88;
    gEfxCurrentInstance = instance;
    Efx_CopyInstanceStateToContext(instance);
    return EfxSequence_IsTagActive(sequenceContext, selector & 0xff);
}
