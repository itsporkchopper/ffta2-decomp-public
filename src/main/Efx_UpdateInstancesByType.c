#pragma optimization_level 3
#pragma opt_loop_invariants off
#include "types.h"

typedef struct S {
    u8 pad[0x16];
    u8 lo : 4;
    u8 hi : 4;
} S;

typedef struct EfxResourceGroupSequenceTableView {
    u8 pad[0x10];
    u8 *w10;
    u8 pad14[8];
    u8 *w1c;
    S *sequenceResources[1];
} EfxResourceGroupSequenceTableView;

typedef struct EfxInstanceUpdateView {
    u8 typeIndex;
    u8 pad1[0xb];
    u32 commandSignalContextMask;
    u8 pad10[0x1c0];
    EfxResourceGroupSequenceTableView *resourceGroup;
    struct EfxInstanceUpdateView *next;
    u8 pad1d8[0x10];
    u16 updateDelayTicks;
    u8 updateSkipLimit;
    u8 updateSkipCounter;
    u8 f1ec : 1;
    u8 g1ec : 7;
    u8 playbackState;
    u8 pad1ee[2];
    u8 sequenceResourceIndex;
    u8 signalProgressCount;
    u16 lo1f2 : 4;
    u16 mid1f2 : 4;
    u16 hi1f2 : 8;
} EfxInstanceUpdateView;

typedef struct {
    u8 pad[0x28];
    u16 fullUpdateTypeMask;
} EfxTypeUpdateMaskView;

extern EfxTypeUpdateMaskView gEfxResourceGroupsByType;
extern EfxInstanceUpdateView *gEfxInstancesByType[];
extern u8 *gEfxCurrentResourceNodeListPointerStorage;
extern u8 *gEfxCurrentResourceGroup;
extern EfxInstanceUpdateView *gEfxCurrentInstance;
extern u8 *gEfxCurrentSequenceResourceTable;
extern u8 *gEfxCurrentTransformResourceTableSlot;
extern u8 *gEfxCurrentNodeResourceTableSlot;
extern u8 *gEfxCurrentElementResourceTableSlot;
extern u8 *gEfxCurrentTransformList;
extern u8 *gEfxCurrentSequenceSlots;
extern u8 *gEfxCurrentNodeContext;
extern void Efx_CopyInstanceStateToContext(EfxInstanceUpdateView *);
extern void EfxTransform_UpdateAll(u32);
extern void EfxNode_UpdateFilteredTransformElementsFixedStep(void);
extern s32 Efx_UpdateSequenceContexts(u32);
extern void Efx_ClearSequencesAndRequestHandleRelease(void);
extern void Efx_SelectSequenceResource(u32);
extern void EfxCommon_UnregisterInstance(EfxInstanceUpdateView *);
extern void Efx_ReleaseInstance(EfxInstanceUpdateView *);
extern void EfxPool_TryReleaseInstance(EfxInstanceUpdateView *);
extern void EfxMap_ReleaseInstance(EfxInstanceUpdateView *);

void Efx_UpdateInstancesByType(u32 typeIndex)
{
    EfxInstanceUpdateView *next;
    u8 *resourceGroupBase;
    EfxInstanceUpdateView *instance;
    u8 n;
    u32 typeUpdateRestricted;
    u32 updateRestricted;
    u32 b;
    u32 m;

    typeUpdateRestricted = 0;
    b = typeUpdateRestricted;
    if (((gEfxResourceGroupsByType.fullUpdateTypeMask >> (typeIndex - 1)) & 1) == 0) {
        typeUpdateRestricted = 1;
    }
    instance = gEfxInstancesByType[typeIndex];
    if (instance == 0) {
        return;
    }
    goto cond;
body:
    updateRestricted = typeUpdateRestricted & 1;
    next = instance->next;
    if (updateRestricted != 0 && instance->playbackState != 1) {
        goto skip;
    }
    resourceGroupBase = (u8 *)instance->resourceGroup;
    gEfxCurrentResourceNodeListPointerStorage = resourceGroupBase + 0x10;
    gEfxCurrentSequenceResourceTable = resourceGroupBase + 0x1c;
    gEfxCurrentTransformResourceTableSlot = resourceGroupBase + 0x220;
    gEfxCurrentNodeResourceTableSlot = resourceGroupBase + 0x224;
    gEfxCurrentElementResourceTableSlot = resourceGroupBase + 0x228;
    gEfxCurrentResourceGroup = resourceGroupBase;
    gEfxCurrentTransformList = (u8 *)instance + 0x38;
    gEfxCurrentSequenceSlots = (u8 *)instance + 0x40;
    gEfxCurrentNodeContext = (u8 *)instance + 0x88;
    gEfxCurrentInstance = instance;
    Efx_CopyInstanceStateToContext(instance);
    switch (instance->playbackState) {
    case 0:
    case 7:
        break;
    case 1:
        if (updateRestricted != 0) {
            EfxTransform_UpdateAll(0);
            EfxNode_UpdateFilteredTransformElementsFixedStep();
            goto skip;
        }
    top:
        if (instance->updateDelayTicks != 0) {
            if (instance->updateDelayTicks < 2) {
                instance->updateDelayTicks = 0;
            } else {
                instance->updateDelayTicks -= 2;
            }
            goto skip;
        }
        if (instance->updateSkipLimit != 0) {
            instance->updateSkipCounter++;
            if (instance->updateSkipCounter <= instance->updateSkipLimit) {
                goto skip;
            }
            instance->updateSkipCounter = 0;
        }
        EfxTransform_UpdateAll(0x2000);
        if (Efx_UpdateSequenceContexts(0x2000) == 0) {
            Efx_ClearSequencesAndRequestHandleRelease();
            switch (instance->f1ec) {
            case 0:
                instance->signalProgressCount = 0;
                instance->commandSignalContextMask = 0;
                instance->playbackState = 2;
                break;
            case 1:
                if (typeIndex == 3) {
                    n = instance->resourceGroup->sequenceResources[instance->sequenceResourceIndex]->hi;
                    if (n == 0) {
                        instance->playbackState = 3;
                    } else if (n == instance->lo1f2) {
                        instance->playbackState = 3;
                    } else {
                        instance->playbackState = 7;
                    }
                } else {
                    instance->playbackState = 3;
                }
                break;
            }
        } else if (b != 0) {
            b = 0;
            goto top;
        }
        break;
    case 2:
        Efx_SelectSequenceResource(instance->sequenceResourceIndex);
        instance->playbackState = 1;
        break;
    case 3:
        switch (instance->typeIndex) {
        case 2:
            EfxCommon_UnregisterInstance(instance);
            Efx_ReleaseInstance(instance);
            break;
        case 1:
            EfxPool_TryReleaseInstance(instance);
            break;
        case 3:
            EfxMap_ReleaseInstance(instance);
            break;
        default:
            Efx_ReleaseInstance(instance);
            break;
        }
        break;
    case 4:
        Efx_SelectSequenceResource(instance->sequenceResourceIndex);
        instance->playbackState = 5;
        break;
    case 5:
        m = instance->mid1f2;
        if (m != 0) {
            instance->mid1f2 = m + 0xffff;
            instance->playbackState = 1;
        }
        break;
    case 6:
        EfxTransform_UpdateAll(0x2000);
        if (Efx_UpdateSequenceContexts(0x2000) == 0) {
            Efx_ClearSequencesAndRequestHandleRelease();
            instance->playbackState = 4;
        }
        instance->playbackState = 5;
        break;
    }
skip:
    instance = next;
cond:
    if (instance != 0) goto body;
}
