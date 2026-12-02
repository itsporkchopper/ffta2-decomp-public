#include "efx_resource_group.h"
#include "efx_sequence_state.h"

typedef struct EfxInstance {
    u8 typeIndex;
    u8 pad1[3];
    u16 handleLow;
    u16 handleHigh;
    u8 pad8[4];
    u32 commandSignalContextMask;
    u8 pad10[0x28];
    EfxTransformList transformList;
    EfxSequenceSlots sequenceSlots;
    u8 pad88[0x148];
    EfxResourceGroup *resourceGroup;
    struct EfxInstance *next;
    struct EfxInstance *prev;
    u8 pad1dc[0xc];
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
    u16 repeatsRemaining : 4;
    u16 hi1f2 : 8;
    u8 pad1f4[0x20];
    void *drawTransformMatrix;
    u8 pad218[0x10];
    u32 f228Pad : 5;
    u32 mirrorDrawX : 1;
    u32 mirrorDrawY : 1;
    u32 drawingSuppressed : 1;
} EfxInstance;

typedef struct {
    EfxResourceGroup *resourceGroups[4];
    EfxInstance *instances[4];
    u32 zeroedWordPair[2];
    u16 fullUpdateTypeMask;
    u16 firstDrawTypeMask;
    u16 secondDrawTypeMask;
    u16 h2e;
    u16 h30;
    u16 pad32;
    u32 w34;
    u32 w38;
    u8 b3c;
    u8 b3d;
    u8 b3e;
    u8 pad3f[0x12];
    u16 h52;
    u16 h54;
    u8 pad56[2];
} EfxInstanceResourceState;

extern EfxInstanceResourceState gEfxResourceGroupsByType;
extern EfxInstance *gEfxInstancesByType[4];
extern u32 gEfxInitStateZeroedWordPair[2];
extern EfxInstance *gEfxCurrentInstance;

void Efx_ReleaseAllResourcesAndInstances(void);
void Efx_DestroyAllInstances(void);
void Efx_ReleaseInstance(EfxInstance *instance);
void Efx_DestroyInstance(EfxInstance *instance);
void Efx_ReleaseInstancesByResourceGroup(EfxResourceGroup *resourceGroup);

typedef struct {
    vu32 matrixPushCommand;
    vu32 matrixPopCommand;
} EfxDrawMatrixStackRegisterView;

extern void MI_CpuFill8(void *destination, u32 fillByte, u32 byteCount);
extern void Efx_CopyInstanceStateToContext(EfxInstance *instance);
extern void EfxNode_UpdateFilteredTransformElementsFixedStep(void);
extern void Efx_ClearSequencesAndRequestHandleRelease(void);
extern void EfxCommon_UnregisterInstance(EfxInstance *);
extern void EfxPool_TryReleaseInstance(EfxInstance *);
extern void EfxMap_ReleaseInstance(EfxInstance *);
extern void G3_MultMtx43(void *matrix43);
extern void MTX_Scale43_(void *matrixOut, s32 scaleXFx12, s32 scaleYFx12, s32 scaleZFx12);
extern void EfxNode_DrawAllThunk(void);
extern void Efx_ReleaseAllResourceNodesThunk(void);
extern void EfxTransformResource_ReleaseTable(void);
extern void EfxNodeResource_ReleaseTable(void);
extern void EfxElementResource_ReleaseTable(void);
extern void Mem_FreeAny(void *allocation);
extern void Efx_ReleaseCurrentTransforms(void);
extern void Efx_ClearCurrentSequenceContexts(void);
extern void Efx_ReleaseCurrentNodes(void);
extern void *Mem_AllocByCategory(u32 byteCount, u32 allocationCategory);
extern void MI_CpuCopy8(void *source, void *destination, u32 byteCount);
extern void Efx_InitializeResourceNodeList(void);
extern void EfxTransformResource_InitTable(void);
extern void EfxNodeResource_InitTable(void);
extern void EfxElementResource_InitTable(void);
extern void *Mem_AllocTailByCategory(u32 byteCount, u32 allocationCategory);
extern void EfxTransform_InitList(void);
extern void EfxNode_InitContext(void);

#pragma opt_lifetimes off
#pragma opt_strength_reduction off

void Efx_InitInstanceAndResourceState(void)
{
    s32 clearWordIndex;

    MI_CpuFill8(&gEfxResourceGroupsByType, 0, sizeof(gEfxResourceGroupsByType));
    clearWordIndex = 0;
    goto c1;
b1:
    gEfxResourceGroupsByType.resourceGroups[clearWordIndex] = 0;
    gEfxInstancesByType[clearWordIndex] = 0;
    clearWordIndex++;
c1:
    if (clearWordIndex < 4) goto b1;
    gEfxResourceGroupsByType.fullUpdateTypeMask = 0xf;
    gEfxResourceGroupsByType.firstDrawTypeMask = 0xf;
    gEfxResourceGroupsByType.secondDrawTypeMask = 0xf;
    gEfxResourceGroupsByType.h2e = 0;
    gEfxResourceGroupsByType.h30 = 0;
    gEfxResourceGroupsByType.w34 = 0;
    clearWordIndex = 0;
    goto c2;
b2:
    gEfxInitStateZeroedWordPair[clearWordIndex] = 0;
    clearWordIndex++;
c2:
    if (clearWordIndex < 2) goto b2;
    gEfxResourceGroupsByType.w38 = 0;
    gEfxResourceGroupsByType.b3c = 0;
    gEfxResourceGroupsByType.b3d = 0;
    gEfxResourceGroupsByType.b3e = 0;
    gEfxResourceGroupsByType.h52 = 0x3c;
    gEfxResourceGroupsByType.h54 = 4;
}
#pragma opt_strength_reduction reset
#pragma opt_lifetimes reset

void Efx_ReleaseAllResourcesAndInstancesThunk(void)
{
    Efx_ReleaseAllResourcesAndInstances();
}

#pragma optimization_level 3
#pragma opt_loop_invariants off

void Efx_UpdateInstancesByType(u32 typeIndex)
{
    EfxInstance *next;
    EfxResourceGroup *resourceGroup;
    EfxInstance *instance;
    u8 n;
    u32 typeUpdateRestricted;
    u32 updateRestricted;
    u32 b;
    u32 repeatCount;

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
    resourceGroup = instance->resourceGroup;
    gEfxCurrentResourceNodeListPointerStorage = &resourceGroup->resourceNodeList;
    gEfxCurrentSequenceResourceTable = &resourceGroup->sequenceTable;
    gEfxCurrentTransformResourceTableSlot = &resourceGroup->transformResources;
    gEfxCurrentNodeResourceTableSlot = &resourceGroup->nodeResources;
    gEfxCurrentElementResourceTableSlot = &resourceGroup->elementResources;
    gEfxCurrentResourceGroup = resourceGroup;
    gEfxCurrentTransformList = &instance->transformList;
    gEfxCurrentSequenceSlots = &instance->sequenceSlots;
    gEfxCurrentNodeContext = (EfxNodeContext *)((u8 *)instance + 0x88);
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
                    n = instance->resourceGroup->sequenceTable.descriptors[instance->sequenceResourceIndex]->header.lastSelector;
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
        repeatCount = instance->repeatsRemaining;
        if (repeatCount != 0) {
            instance->repeatsRemaining = repeatCount + 0xffff;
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
#pragma opt_loop_invariants reset
#pragma optimization_level reset

u32 Efx_DrawInstancesByType(s32 typeIndex)
{
    EfxInstance *instance = gEfxInstancesByType[typeIndex];
    EfxInstance *nextInstance;
    EfxResourceGroup *resourceGroup;
    u8 reflectionMatrix43[0x30];
    EfxDrawMatrixStackRegisterView *matrixStackRegisters = (EfxDrawMatrixStackRegisterView *)0x04000444;
    if (instance == 0) return 0;
    if ((((gEfxResourceGroupsByType.firstDrawTypeMask & gEfxResourceGroupsByType.secondDrawTypeMask) >> (typeIndex - 1)) & 1) == 0) return 0;
    goto test;
body:
    matrixStackRegisters->matrixPushCommand = 0;
    nextInstance = instance->next;
    if (instance->updateDelayTicks != 0) goto next;
    if (instance->drawingSuppressed == 1) goto next;
    if (instance->drawTransformMatrix != 0) G3_MultMtx43(instance->drawTransformMatrix);
    if (instance->mirrorDrawX != 1 && instance->mirrorDrawY != 1) goto glob;
    if (instance->mirrorDrawX == 1 && instance->mirrorDrawY == 1) {
        MTX_Scale43_(reflectionMatrix43, -0x1000, -0x1000, 0x1000);
    } else if (instance->mirrorDrawX == 1) {
        MTX_Scale43_(reflectionMatrix43, -0x1000, 0x1000, 0x1000);
    } else if (instance->mirrorDrawY == 1) {
        MTX_Scale43_(reflectionMatrix43, 0x1000, -0x1000, 0x1000);
    }
    G3_MultMtx43(reflectionMatrix43);
glob:
    resourceGroup = instance->resourceGroup;
    gEfxCurrentResourceNodeListPointerStorage = &resourceGroup->resourceNodeList;
    gEfxCurrentTransformList = &instance->transformList;
    gEfxCurrentResourceGroup = resourceGroup;
    gEfxCurrentSequenceResourceTable = &resourceGroup->sequenceTable;
    gEfxCurrentTransformResourceTableSlot = &resourceGroup->transformResources;
    gEfxCurrentNodeResourceTableSlot = &resourceGroup->nodeResources;
    gEfxCurrentElementResourceTableSlot = &resourceGroup->elementResources;
    gEfxCurrentSequenceSlots = &instance->sequenceSlots;
    gEfxCurrentInstance = instance;
    gEfxCurrentNodeContext = (EfxNodeContext *)((u8 *)instance + 0x88);
    Efx_CopyInstanceStateToContext(instance);
    EfxNode_DrawAllThunk();
next:
    instance = nextInstance;
    matrixStackRegisters->matrixPopCommand = 1;
test:
    if (instance != 0) goto body;
    return 1;
}

void Efx_ReleaseAllResourcesAndInstances(void)
{
    s32 typeIndex = 0;
    EfxResourceGroup *group;
    EfxResourceGroup *nextGroup;
    EfxResourceGroup *noGroup = 0;
    goto ftest;
floop:
    group = gEfxResourceGroupsByType.resourceGroups[typeIndex];
    if (group == 0) goto next;
    goto test;
body:
    nextGroup = group->next;
    Efx_ReleaseResourceGroup(group);
    group = nextGroup;
test:
    if (group != 0) goto body;
    gEfxResourceGroupsByType.resourceGroups[typeIndex] = noGroup;
next:
    typeIndex++;
ftest:
    if (typeIndex < 4) goto floop;
    Efx_DestroyAllInstances();
}

void Efx_ReleaseResourceGroup(EfxResourceGroup *group)
{
    if (group == 0) return;
    if (group->prev != 0) {
        group->prev->next = group->next;
    } else {
        gEfxResourceGroupsByType.resourceGroups[group->typeIndex] = group->next;
    }
    if (group->next != 0) {
        group->next->prev = group->prev;
    }
    gEfxCurrentResourceGroup = group;
    gEfxCurrentResourceNodeListPointerStorage = &group->resourceNodeList;
    Efx_ReleaseAllResourceNodesThunk();
    gEfxCurrentSequenceResourceTable = &group->sequenceTable;
    EfxSequenceResource_ClearTable();
    gEfxCurrentTransformResourceTableSlot = &group->transformResources;
    EfxTransformResource_ReleaseTable();
    gEfxCurrentNodeResourceTableSlot = &group->nodeResources;
    EfxNodeResource_ReleaseTable();
    gEfxCurrentElementResourceTableSlot = &group->elementResources;
    EfxElementResource_ReleaseTable();
    Efx_ReleaseInstancesByResourceGroup(group);
    Mem_FreeAny(group);
}

void Efx_DestroyAllInstances(void)
{
    s32 typeIndex = 0;
    EfxInstance *instance;
    EfxInstance *nextInstance;
    EfxInstance *noInstance = 0;
    goto ftest;
floop:
    instance = gEfxInstancesByType[typeIndex];
    if (instance == 0) goto next;
    goto test;
body:
    nextInstance = instance->next;
    Efx_DestroyInstance(instance);
    instance = nextInstance;
test:
    if (instance != 0) goto body;
    gEfxInstancesByType[typeIndex] = noInstance;
next:
    typeIndex++;
ftest:
    if (typeIndex < 4) goto floop;
}

void Efx_ReleaseInstancesByType(s32 typeIndex)
{
    EfxInstance *instance;
    EfxInstance *nextInstance;
    instance = gEfxInstancesByType[typeIndex];
    if (instance == 0) return;
    goto test;
body:
    nextInstance = instance->next;
    Efx_DestroyInstance(instance);
    instance = nextInstance;
test:
    if (instance != 0) goto body;
    gEfxInstancesByType[typeIndex] = 0;
}

void Efx_ReleaseInstance(EfxInstance *instanceToRelease)
{
    EfxInstance *instance;
    EfxInstance *nextInstance;
    u8 typeIndex;
    if (instanceToRelease == 0) return;
    typeIndex = instanceToRelease->typeIndex;
    instance = gEfxInstancesByType[typeIndex];
    goto test;
body:
    nextInstance = instance->next;
    if (instance == instanceToRelease) {
        if (instance->prev == 0) {
            gEfxInstancesByType[typeIndex] = nextInstance;
        } else {
            instance->prev->next = nextInstance;
        }
        if (instance->next != 0) {
            instance->next->prev = instance->prev;
        }
        Efx_DestroyInstance(instance);
        return;
    }
    instance = nextInstance;
test:
    if (instance != 0) goto body;
}

void Efx_DestroyInstance(EfxInstance *instance)
{
    if (instance == 0) return;
    gEfxCurrentInstance = instance;
    gEfxCurrentTransformList = &instance->transformList;
    Efx_ReleaseCurrentTransforms();
    gEfxCurrentSequenceSlots = &instance->sequenceSlots;
    Efx_ClearCurrentSequenceContexts();
    gEfxCurrentNodeContext = (EfxNodeContext *)((u8 *)instance + 0x88);
    Efx_ReleaseCurrentNodes();
    Mem_FreeAny(instance);
}

void Efx_ReleaseInstancesByResourceGroup(EfxResourceGroup *resourceGroup)
{
    EfxInstance *instance;
    EfxInstance *nextInstance;
    u8 typeIndex;
    if (resourceGroup == 0) return;
    typeIndex = resourceGroup->typeIndex;
    instance = gEfxInstancesByType[typeIndex];
    goto test;
body:
    nextInstance = instance->next;
    if (instance->resourceGroup == resourceGroup) {
        if (instance->prev == 0) {
            gEfxInstancesByType[typeIndex] = nextInstance;
        } else {
            instance->prev->next = nextInstance;
        }
        if (instance->next != 0) {
            instance->next->prev = instance->prev;
        }
        Efx_DestroyInstance(instance);
    }
    instance = nextInstance;
test:
    if (instance != 0) goto body;
}

EfxResourceGroup *Efx_FindResourceGroup(EfxResourceGroup *groupKey)
{
    EfxResourceGroup *group;
    if (groupKey == 0) return 0;
    group = gEfxResourceGroupsByType.resourceGroups[groupKey->typeIndex];
    if (group != 0) {
        goto test;
body:
        if (group->resourceId == groupKey->resourceId) return group;
        group = group->next;
test:
        if (group != 0) goto body;
    }
    return 0;
}

EfxInstance *Efx_FindInstance(EfxInstance *instanceKey)
{
    EfxInstance *instance;
    u16 handleLow;
    if (instanceKey == 0) return 0;
    handleLow = instanceKey->handleLow;
    instance = gEfxInstancesByType[instanceKey->typeIndex];
    if (instance != 0) {
        goto test;
body:
        if (instance->handleLow == handleLow && instance->handleHigh == instanceKey->handleHigh) return instance;
        instance = instance->next;
test:
        if (instance != 0) goto body;
    }
    return 0;
}

EfxResourceGroup *Efx_CreateResourceGroup(EfxResourceGroup *prototype)
{
    EfxResourceGroup *group;
    EfxResourceGroup *previousHead;
    u8 typeIndex;
    if (prototype == 0) return 0;
    group = Mem_AllocByCategory(0x24c, 0);
    MI_CpuCopy8(prototype, group, 0x24c);
    typeIndex = prototype->typeIndex;
    previousHead = gEfxResourceGroupsByType.resourceGroups[typeIndex];
    if (previousHead != 0) {
        previousHead->prev = group;
    } else {
        previousHead = 0;
    }
    group->next = previousHead;
    group->prev = 0;
    gEfxResourceGroupsByType.resourceGroups[typeIndex] = group;
    group->packedNodeBlock = 0;
    group->packedElementBlock = 0;
    group->packedTransformBlock = 0;
    group->packedSequenceBlock = 0;
    gEfxCurrentResourceGroup = group;
    gEfxCurrentResourceNodeListPointerStorage = &group->resourceNodeList;
    Efx_InitializeResourceNodeList();
    gEfxCurrentSequenceResourceTable = &group->sequenceTable;
    EfxSequenceResource_InitTable();
    gEfxCurrentTransformResourceTableSlot = &group->transformResources;
    EfxTransformResource_InitTable();
    gEfxCurrentNodeResourceTableSlot = &group->nodeResources;
    EfxNodeResource_InitTable();
    gEfxCurrentElementResourceTableSlot = &group->elementResources;
    EfxElementResource_InitTable();
    return group;
}

EfxInstance *Efx_CreateInstance(EfxInstance *prototype)
{
    EfxInstance *instance;
    EfxInstance *previousHead;
    u8 typeIndex;
    if (prototype == 0) return 0;
    instance = Mem_AllocTailByCategory(0x22c, 0);
    MI_CpuCopy8(prototype, instance, 0x22c);
    typeIndex = prototype->typeIndex;
    previousHead = gEfxInstancesByType[typeIndex];
    if (previousHead != 0) {
        previousHead->prev = instance;
    } else {
        previousHead = 0;
    }
    instance->next = previousHead;
    instance->prev = 0;
    gEfxInstancesByType[typeIndex] = instance;
    gEfxCurrentInstance = instance;
    gEfxCurrentTransformList = &instance->transformList;
    EfxTransform_InitList();
    gEfxCurrentSequenceSlots = &instance->sequenceSlots;
    Efx_InitSequenceContexts();
    gEfxCurrentNodeContext = (EfxNodeContext *)((u8 *)instance + 0x88);
    EfxNode_InitContext();
    instance->drawTransformMatrix = 0;
    return instance;
}
