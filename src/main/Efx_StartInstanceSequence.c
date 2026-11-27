#include "types.h"

typedef struct EfxSequenceStartResourcePrefixView { u8 pad[0xa]; u8 idx[0x22]; u32 commandDescriptors[1]; } EfxSequenceStartResourcePrefixView;
typedef struct EfxSequenceStartStatePrefixView { u8 commandSlotStorage[0x60]; EfxSequenceStartResourcePrefixView *descriptor; } EfxSequenceStartStatePrefixView;
typedef struct EfxInstanceSequenceStartAccessView {
    u8 pad0[0x38];
    u8 transformListStorage[8];
    EfxSequenceStartStatePrefixView *sequenceContext;
    u8 pad1[0x1d0 - 0x44];
    u8 *resourceGroup;
    u8 pad2[0x1ed - 0x1d4];
    u8 playbackState;
    u8 pad3[2];
    u8 sequenceResourceIndex;
    u8 pad4[0x1f2 - 0x1f1];
    u16 h1f2;
    u8 pad5[0x21c - 0x1f4];
    u8 b21c;
    u8 b21d;
} EfxInstanceSequenceStartAccessView;
extern void *gEfxCurrentResourceGroup;
extern void *gEfxCurrentInstance;
extern void *gEfxCurrentResourceNodeListPointerStorage;
extern void *gEfxCurrentSequenceResourceTable;
extern void *gEfxCurrentTransformResourceTableSlot;
extern void *gEfxCurrentNodeResourceTableSlot;
extern void *gEfxCurrentElementResourceTableSlot;
extern void *gEfxCurrentTransformList;
extern EfxSequenceStartStatePrefixView **gEfxCurrentSequenceSlots;
extern void *gEfxCurrentNodeContext;
extern u32 gEfxSequenceAndPresentationControlStorage;
extern void Efx_CopyInstanceStateToContext(EfxInstanceSequenceStartAccessView *instance);
extern void Efx_AttachSequenceResource(u32 sequenceResourceIndex);
extern void Efx_SelectSequenceResource(u32 sequenceResourceIndex);
extern u32 EfxSequence_StartCommand(EfxSequenceStartStatePrefixView *sequence, u32 commandResourceAddress, u32 sequenceSelectorTag, u32 c, u32 d);

#pragma opt_propagation off
u32 Efx_StartInstanceSequence(EfxInstanceSequenceStartAccessView *instance, u32 selector)
{
    u8 *resourceGroup = instance->resourceGroup;
    EfxSequenceStartStatePrefixView *sequenceContext;
    u32 playbackState;
    gEfxCurrentResourceNodeListPointerStorage = resourceGroup + 0x10;
    gEfxCurrentSequenceResourceTable = resourceGroup + 0x1c;
    gEfxCurrentTransformResourceTableSlot = resourceGroup + 0x220;
    gEfxCurrentNodeResourceTableSlot = resourceGroup + 0x224;
    gEfxCurrentElementResourceTableSlot = resourceGroup + 0x228;
    gEfxCurrentResourceGroup = resourceGroup;
    gEfxCurrentTransformList = (u8 *)instance + 0x38;
    gEfxCurrentSequenceSlots = (EfxSequenceStartStatePrefixView **)((u8 *)instance + 0x40);
    gEfxCurrentNodeContext = (u8 *)instance + 0x88;
    gEfxCurrentInstance = instance;
    Efx_CopyInstanceStateToContext(instance);
    sequenceContext = instance->sequenceContext;
    if (sequenceContext == 0) {
        playbackState = instance->playbackState;
        if (playbackState != 7) goto c30;
l1:
        Efx_AttachSequenceResource(instance->sequenceResourceIndex);
        sequenceContext = *gEfxCurrentSequenceSlots;
        if (sequenceContext == 0) return 0;
        instance->playbackState = 1;
        instance->h1f2 |= 0x400;
        goto l2;
c30:
        if (playbackState == 2) {
            if (selector != 0) gEfxSequenceAndPresentationControlStorage = 1;
            Efx_SelectSequenceResource(instance->sequenceResourceIndex);
            gEfxSequenceAndPresentationControlStorage = 0;
            instance->playbackState = 1;
            sequenceContext = instance->sequenceContext;
            if (sequenceContext == 0) return 0;
        } else {
            if (playbackState == 1) goto l1;
            return 0;
        }
    }
l2:
    {
        EfxSequenceStartResourcePrefixView *descriptor = sequenceContext->descriptor;
        u8 *selectorMap = (u8 *)descriptor + 10;
        u32 commandIndex = selectorMap[selector];
        if (commandIndex == 0) return 0;
        return EfxSequence_StartCommand(sequenceContext, descriptor->commandDescriptors[commandIndex], selector & 0xff, instance->b21c, instance->b21d);
    }
}
