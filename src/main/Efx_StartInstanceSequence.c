#include "types.h"

typedef struct S { u8 pad[0xa]; u8 idx[0x22]; u32 commandDescriptors[1]; } S;
typedef struct T { u8 pad[0x60]; S *descriptor; } T;
typedef struct O {
    u8 pad0[0x38];
    u8 f38[8];
    T *sequenceContext;
    u8 pad1[0x1d0 - 0x44];
    u8 *resourceGroup;
    u8 pad2[0x1ed - 0x1d4];
    u8 b1ed;
    u8 pad3[2];
    u8 sequenceResourceIndex;
    u8 pad4[0x1f2 - 0x1f1];
    u16 h1f2;
    u8 pad5[0x21c - 0x1f4];
    u8 b21c;
    u8 b21d;
} O;
extern void *gEfxCurrentResourceGroup;
extern void *gEfxCurrentInstance;
extern void *gEfxCurrentResourceNodeListPointerStorage;
extern void *gEfxCurrentSequenceResourceTable;
extern void *gEfxCurrentTransformResourceTableSlot;
extern void *gEfxCurrentNodeResourceTableSlot;
extern void *gEfxCurrentElementResourceTableSlot;
extern void *gEfxCurrentTransformList;
extern T **gEfxCurrentSequenceSlots;
extern void *gEfxCurrentNodeContext;
extern u32 gEfxSequenceAndPresentationControlStorage;
extern void Efx_CopyInstanceStateToContext(O *o);
extern void Efx_AttachSequenceResource(u32 v);
extern void Efx_SelectSequenceResource(u32 v);
extern u32 EfxSequence_StartCommand(T *t, u32 w, u32 b, u32 c, u32 d);

#pragma opt_propagation off
u32 Efx_StartInstanceSequence(O *instance, u32 selector)
{
    u8 *resourceGroup = instance->resourceGroup;
    T *sequenceContext;
    u32 c;
    gEfxCurrentResourceNodeListPointerStorage = resourceGroup + 0x10;
    gEfxCurrentSequenceResourceTable = resourceGroup + 0x1c;
    gEfxCurrentTransformResourceTableSlot = resourceGroup + 0x220;
    gEfxCurrentNodeResourceTableSlot = resourceGroup + 0x224;
    gEfxCurrentElementResourceTableSlot = resourceGroup + 0x228;
    gEfxCurrentResourceGroup = resourceGroup;
    gEfxCurrentTransformList = (u8 *)instance + 0x38;
    gEfxCurrentSequenceSlots = (T **)((u8 *)instance + 0x40);
    gEfxCurrentNodeContext = (u8 *)instance + 0x88;
    gEfxCurrentInstance = instance;
    Efx_CopyInstanceStateToContext(instance);
    sequenceContext = instance->sequenceContext;
    if (sequenceContext == 0) {
        c = instance->b1ed;
        if (c != 7) goto c30;
l1:
        Efx_AttachSequenceResource(instance->sequenceResourceIndex);
        sequenceContext = *gEfxCurrentSequenceSlots;
        if (sequenceContext == 0) return 0;
        instance->b1ed = 1;
        instance->h1f2 |= 0x400;
        goto l2;
c30:
        if (c == 2) {
            if (selector != 0) gEfxSequenceAndPresentationControlStorage = 1;
            Efx_SelectSequenceResource(instance->sequenceResourceIndex);
            gEfxSequenceAndPresentationControlStorage = 0;
            instance->b1ed = 1;
            sequenceContext = instance->sequenceContext;
            if (sequenceContext == 0) return 0;
        } else {
            if (c == 1) goto l1;
            return 0;
        }
    }
l2:
    {
        S *descriptor = sequenceContext->descriptor;
        u8 *selectorMap = (u8 *)descriptor + 10;
        u32 commandIndex = selectorMap[selector];
        if (commandIndex == 0) return 0;
        return EfxSequence_StartCommand(sequenceContext, descriptor->commandDescriptors[commandIndex], selector & 0xff, instance->b21c, instance->b21d);
    }
}
