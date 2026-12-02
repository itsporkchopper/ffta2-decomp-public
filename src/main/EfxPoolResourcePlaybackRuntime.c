#include "efx_audio_archive.h"
#include "efx_common.h"
#include "efx_load_request.h"
#include "efx_packed_resource.h"
#include "efx_resource_group.h"
#include "efx_scene_transitions.h"
#include "efx_pool_entries.h"
#include "efx_pool_shared_state.h"
#include "efx_timed_event.h"
#include "efx_sequence_resource.h"

typedef struct EfxSequenceSelectorLimitPrefixView {
    u8 pad[0x16];
    u8 lo : 4;
    u8 sequenceSelectorLimit : 4;
} EfxSequenceSelectorLimitPrefixView;

typedef struct EfxPoolResourceGroupView {
    u8 pad[0x20];
    EfxSequenceSelectorLimitPrefixView *sequenceResources[1];
} EfxPoolResourceGroupView;

typedef struct EfxPoolInstanceView {
    u8 pad0[8];
    u8 primaryBattleSlot;
    u8 pad9[7];
    u8 initialData[0x1c0];
    EfxPoolResourceGroupView *resourceGroup;
    u8 pad1d4[0x1ed - 0x1d4];
    u8 playbackState;
    u8 pad1ee;
    u8 attachmentCount;
    u8 sequenceResourceIndex;
    u8 b1f1;
    u16 h1f2;
    u8 releaseDeferralCallsRemaining;
    u8 pad1f5[0x21c - 0x1f5];
    u8 cameraFocusTileX;
    u8 cameraFocusTileY;
    s16 resourceOffsetWorldX;
    s16 resourceOffsetWorldHeight;
    s16 resourceOffsetWorldZ;
    u8 pad224[4];
    u32 w228;
} EfxPoolInstanceView;


extern u8 gEfxPoolSharedTileInitialByteStorage;
extern u8 gEfxFirstAttachmentTileX[];
extern u8 gEfxAttachmentTileRecordTail[];
extern EfxResourceDataView gEfxPoolResourceHeapOverrideIds[];
extern u8 gEfxPoolSharedEfxAlphaFactor[];
extern EfxActorPaletteTransition gEfxFirstActorPaletteTransitionByteCount[];

extern void MI_CpuFill8(void *, u32, u32);
extern s32 Efx_RequestMagicResource(u32 magicResourceId, u32 sequenceResourceIndex);
extern u32 Efx_GetHandleStatus(u32 handle);
extern u32 EfxPool_CreateLoadRequest(u32 resourceKind, u32 resourceId, u32 sequenceResourceIndex);
extern u32 EfxPool_CreateInstance(EfxPoolInstanceRequest *request);
extern u32 EfxPool_RequestReleaseThunk(u32 handle);
extern void EfxElement_SetSceneActorCaptureEnabled(u32);
extern void EfxAudio_RequestArchiveReleaseAll(void);
extern void Mem_FreeAny(u32);
extern u32 Efx_IsSequenceSelectorSupported(s32 lookupKind, u32 effectHandle, u32 sequenceSelector);
extern s32 EfxAudio_IsArchiveReleaseFinished(void);

static inline EfxPoolEntry *EfxPool_FindEntry(u32 handle)
{
    EfxPoolEntry *entry;
    EfxPoolHandleBits *handleBits = (EfxPoolHandleBits *)&handle;
    if (handleBits->slotIndex >= 16) {
        entry = 0;
    } else {
        entry = &gEfxPoolEntryAndLoadStatePrefix.entries[handleBits->slotIndex];
        if (entry->handle.value != handle) {
            entry = 0;
        }
    }
    return entry;
}

/* The part of the EfxResourceDataView object (gEfxPoolResourceHeapOverrideIds) from the
 * sequence map on. Its first 0x10 bytes are also read by EfxPool_CreateLoadRequest, which
 * is outside this unit, so they are not owned here. */
typedef struct {
    s8 resourceSelectors[9][9];
    s8 sequenceSelectors[4][7];
    s8 sharedEfxAlphaFactor;
    u8 sharedEfxAlphaFactorReserved[2];
    u32 currentResourceKind;
} EfxPoolResourceDataTail;

// linker-alias: gEfxPoolMappedSequenceIds gEfxPoolSequenceMapSelectors 81 .data
// linker-alias: gEfxPoolSharedEfxAlphaFactor gEfxPoolSequenceMapSelectors 0x6d .data
// linker-alias: gEfxPoolSharedEfxAlphaFactorUnreferencedStorage gEfxPoolSequenceMapSelectors 0x6e .data
// linker-alias: gEfxCurrentResourceKind gEfxPoolSequenceMapSelectors 0x70 .data
EfxPoolResourceDataTail gEfxPoolSequenceMapSelectors = {
    {
        {-1, 0, 0, 0, 0, 0, 0, 0, -1},
        {-1, 0, 0, 0, 0, 0, 0, 0, -1},
        {-1, 0, 0, 0, 0, 0, 0, 0, -1},
        {-1, -1, -1, -1, -1, -1, -1, -1, -1},
        {-1, 0, 0, 0, 0, 0, 0, 0, 1},
        {-1, -1, -1, -1, -1, -1, -1, -1, -1},
        {-1, 2, 1, 1, 1, 1, -1, -1, -1},
        {-1, 1, -1, -1, -1, -1, -1, -1, -1},
        {-1, 3, 3, 3, 3, 3, 3, 3, -1},
    },
    {
        {-1, 1, 1, 1, 2, 3, -1},
        {-1, -1, -1, -1, 1, 2, -1},
        {-1, -1, -1, -1, 1, 2, 3},
        {-1, 1, 1, 2, 3, 4, -1},
    },
    0x1f,
    {0, 0},
    9,
};
extern s8 gEfxPoolMappedSequenceIds[];

typedef struct {
    u32 handle;
    u8 sequenceSelector, primaryAttachmentSlotCode, cameraFocusTileX, cameraFocusTileY;
    u8 reorderPrimaryAttachment : 1;
    u8 rem : 7;
} EfxPoolSequenceStartRequestView;

extern void MI_CpuCopy8(void *, void *, u32);
extern void Mem_SetAllocMode(u32);
extern void Mem_ResetAllocMode(void);
extern void Efx_SetNewSpriteTextureXFlipEnabled(u32);
extern s32 Efx_StartInstanceSequence(EfxPoolInstanceView *instance, s32 sequenceSelector);
extern BOOL EfxPool_StartSequence(u32 handle, s32 sequenceSelector);
extern u32 Efx_IsHandleSequenceActive(u32 handle, u32 selector);
extern void Efx_RequestHandleRelease(u32);
extern void EfxCommand_ArmNextMultiTargetSignalOverride(u8);

u32 EfxPool_StartMappedSequenceWithInitialData(u32 handle, s32 sequenceMapIndex, u8 primaryBattleSlot, void *initialData, u32 initialDataByteCount, u32 spriteTextureXFlipEnabled)
{
    EfxPoolEntry *entry;
    s32 sequenceMapRowIndex;
    s32 mappedSequenceSelector;
    s8 *mappingRow;

    if (sequenceMapIndex <= 0) {
        return 0;
    }
    if (sequenceMapIndex >= 11) {
        return 0;
    }
    entry = EfxPool_FindEntry(handle);
    if (entry == 0) {
        return 0;
    }
    if (entry->instance == 0) {
        return 0;
    }
    ((EfxPoolInstanceView *)entry->instance)->primaryBattleSlot = primaryBattleSlot;
    MI_CpuCopy8(initialData, ((EfxPoolInstanceView *)entry->instance)->initialData, initialDataByteCount);
    ((EfxPoolInstanceView *)entry->instance)->attachmentCount = initialDataByteCount;
    mappingRow = (s8 *)&gEfxPoolSequenceMapSelectors + (entry->resourceId - 0x176) * 9;
    sequenceMapRowIndex = mappingRow[((EfxPoolInstanceView *)entry->instance)->sequenceResourceIndex];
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

s32 Efx_RequestUnitTransitionResource(void)
{
    return Efx_RequestMagicResource(0x18f, 1);
}

s32 Efx_RequestDelayedUnitTransitionResource(void)
{
    return Efx_RequestMagicResource(0x18f, 2);
}

u32 EfxPool_CreateInstanceWithInitialData(u32 handle, u32 initialData, u32 initialDataSize)
{
    EfxPoolInstanceRequest request;

    MI_CpuFill8(&request, 0, 0x30);
    request.handle = handle;
    request.initialDataAddress = initialData;
    request.initialDataSize = initialDataSize;
    return EfxPool_CreateInstance(&request);
}

BOOL EfxPool_StartSequenceThunk(u32 handle, s32 sequenceSelector)
{
    return EfxPool_StartSequence(handle, sequenceSelector);
}

s32 Efx_RequestUnitHideSequenceResource(void)
{
    return Efx_RequestMagicResource(0xa7, 4);
}

u32 EfxPool_CreateInstanceFromHandle(u32 handle)
{
    EfxPoolInstanceRequest request;

    MI_CpuFill8(&request, 0, 0x30);
    request.handle = handle;
    return EfxPool_CreateInstance(&request);
}

u32 EfxPool_StartSequenceWithInitialByte(u32 handle, u8 initialDataByte)
{
    EfxPoolEntry *entry;

    entry = EfxPool_FindEntry(handle);
    if (entry == 0) {
        return 0;
    }
    if (entry->instance == 0) {
        return 0;
    }
    ((EfxPoolInstanceView *)entry->instance)->initialData[0] = initialDataByte;
    ((EfxPoolInstanceView *)entry->instance)->attachmentCount = 1;
    return EfxPool_StartSequence(handle, 1);
}

u32 Efx_IsHandleSequenceTagOneActive(u32 handle)
{
    return Efx_IsHandleSequenceActive(handle, 1);
}

void Efx_RequestHandleReleaseThunk(u32 handle)
{
    Efx_RequestHandleRelease(handle);
}

s32 BattleVisual_RequestCrideScriptEffectResource(void)
{
    return Efx_RequestMagicResource(0xa7, 3);
}

u32 BattleVisual_CreateCrideScriptEffectInstance(u32 handle, u32 firstInitialDataWord, ...)
{
    EfxPoolInstanceRequest request;

    MI_CpuFill8(&request, 0, 0x30);
    request.handle = handle;
    request.initialDataAddress = (u32)&firstInitialDataWord;
    request.initialDataSize = 1;
    return EfxPool_CreateInstance(&request);
}

s32 BattleVisual_RequestCrideOffScriptEffectResource(void)
{
    return Efx_RequestMagicResource(0xa7, 2);
}

u32 BattleVisual_CreateCrideOffScriptEffectInstance(u32 handle, u32 firstInitialDataWord, ...)
{
    EfxPoolInstanceRequest request;

    MI_CpuFill8(&request, 0, 0x30);
    request.handle = handle;
    request.initialDataAddress = (u32)&firstInitialDataWord;
    request.initialDataSize = 1;
    return EfxPool_CreateInstance(&request);
}

s32 Efx_RequestReactionPresentationResource(u32 selector, u32 fallbackSequenceResourceIndex)
{
    switch (selector) {
    case 0:
        selector = 0x48;
        fallbackSequenceResourceIndex = 4;
        break;
    case 1:
        selector = 0x50;
        fallbackSequenceResourceIndex = 1;
        break;
    case 2:
        selector = 0xa1;
        fallbackSequenceResourceIndex = 2;
        break;
    }
    return Efx_RequestMagicResource(selector, fallbackSequenceResourceIndex);
}

u32 EfxPool_CreateInstanceWithUnitSlot(u32 handle, u32 firstInitialDataWord, ...)
{
    EfxPoolInstanceRequest request;
    char *initialData;

    MI_CpuFill8(&request, 0, 0x30);
    initialData = (char *)&firstInitialDataWord;
    request.handle = handle;
    request.primaryBattleSlot = *(u8 *)&firstInitialDataWord;
    request.initialDataAddress = (u32)initialData;
    request.initialDataSize = 1;
    return EfxPool_CreateInstance(&request);
}

#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
BOOL EfxPool_StartSequenceWithParameters(EfxPoolSequenceStartRequestView *request)
{
    EfxPoolEntry *entry;
    EfxPoolInstanceView *instance;
    s32 attachmentIndex;
    u8 previousPrimaryAttachmentSlotCode, nextSignalOverrideSlotCode;
    entry = EfxPool_FindEntry(request->handle);
    if (entry == 0) return 0;
    instance = entry->instance;
    if (instance == 0) return 0;
    if (request->reorderPrimaryAttachment == 1) {
        instance->w228 &= ~0x100;
        previousPrimaryAttachmentSlotCode = instance->initialData[0];
        instance->initialData[0] = request->primaryAttachmentSlotCode;
        nextSignalOverrideSlotCode = instance->initialData[1];
        attachmentIndex = 1;
        goto cond;
    body:
        if (request->primaryAttachmentSlotCode == instance->initialData[attachmentIndex]) {
            instance->initialData[attachmentIndex] = previousPrimaryAttachmentSlotCode;
            if (attachmentIndex == instance->attachmentCount - 1) nextSignalOverrideSlotCode = 0;
            else nextSignalOverrideSlotCode = instance->initialData[attachmentIndex + 1];
            goto done;
        }
        attachmentIndex++;
    cond:
        if (attachmentIndex < instance->attachmentCount) goto body;
    done:
        EfxCommand_ArmNextMultiTargetSignalOverride(nextSignalOverrideSlotCode);
    } else {
        instance->w228 |= 0x100;
    }
    instance->cameraFocusTileX = request->cameraFocusTileX;
    instance->cameraFocusTileY = request->cameraFocusTileY;
    return EfxPool_StartSequence(request->handle, request->sequenceSelector);
}
#pragma opt_strength_reduction reset
#pragma opt_loop_invariants reset

s32 Efx_RequestUnitPresentationResource(void)
{
    return Efx_RequestMagicResource(0xbb, 1);
}

s32 EfxPool_CreateInstanceAndStartSequence(u32 handle)
{
    EfxPoolInstanceRequest request;

    MI_CpuFill8(&request, 0, 0x30);
    request.handle = handle;
    if (EfxPool_CreateInstance(&request) == 0) {
        return 0;
    }
    return EfxPool_StartSequence(handle, 1);
}

s32 EfxPool_StartUnitPresentationClosingSequence(u32 handle)
{
    return EfxPool_StartSequence(handle, 2);
}

void EfxPool_RequestSharedMagicResource(void)
{
    gEfxPoolSharedMagicResourceHandle.resourceControl.magicResourceHandle = Efx_RequestMagicResource(0x84, 1);
}

BOOL EfxPool_IsSharedHandleReady(void)
{
    return Efx_GetHandleStatus(gEfxPoolSharedMagicResourceHandle.resourceControl.magicResourceHandle) == 2;
}

void EfxPool_CreateTileInstanceFromSharedHandle(u8 cameraFocusTileX, u8 cameraFocusTileY, u32 attachmentSignalCallbackAddress, u32 attachmentSignalArgument)
{
    EfxPoolInstanceRequest instanceRequest;

    MI_CpuFill8(&instanceRequest, 0, 0x30);
    instanceRequest.handle = gEfxPoolSharedMagicResourceHandle.resourceControl.magicResourceHandle;
    instanceRequest.cameraFocusTileX = cameraFocusTileX;
    instanceRequest.cameraFocusTileY = cameraFocusTileY;
    instanceRequest.attachmentSignalCallbackAddress = attachmentSignalCallbackAddress;
    instanceRequest.attachmentSignalArgument = attachmentSignalArgument;
    instanceRequest.initialDataSize = 1;
    instanceRequest.initialDataAddress = (u32)&gEfxPoolSharedTileInitialByteStorage;
    EfxPool_CreateInstance(&instanceRequest);
}

BOOL EfxPool_PollSharedHandleRelease(void)
{
    if (gEfxPoolSharedMagicResourceHandle.resourceControl.magicResourceHandle == 0) {
        return 1;
    }
    if (Efx_GetHandleStatus(gEfxPoolSharedMagicResourceHandle.resourceControl.magicResourceHandle) != 5) {
        return 0;
    }
    gEfxPoolSharedMagicResourceHandle.resourceControl.magicResourceHandle = 0;
    return 1;
}

void EfxPool_BeginSharedEfxLoad(s32 resourceId)
{
    if (gEfxPoolSharedMagicResourceHandle.resourceControl.sharedEfxHandle != 0) {
        return;
    }
    if (resourceId >= 8) {
        return;
    }
    gEfxPoolSharedMagicResourceHandle.resourceControl.sharedEfxHandle = EfxPool_CreateLoadRequest(8, resourceId, 1);
}

BOOL EfxPool_IsSharedEfxLoadReady(void)
{
    if (gEfxPoolSharedMagicResourceHandle.resourceControl.sharedEfxHandle == 0) {
        return 1;
    }
    return Efx_GetHandleStatus(gEfxPoolSharedMagicResourceHandle.resourceControl.sharedEfxHandle) == 2;
}

void EfxPool_CreateSharedEfxInstance(void)
{
    EfxPoolInstanceRequest instanceRequest;

    if (gEfxPoolSharedMagicResourceHandle.resourceControl.sharedEfxHandle == 0) {
        return;
    }
    MI_CpuFill8(&instanceRequest, 0, 0x30);
    instanceRequest.handle = gEfxPoolSharedMagicResourceHandle.resourceControl.sharedEfxHandle;
    gEfxPoolResourceHeapOverrideIds[0].sharedEfxAlphaFactor = 0x1f;
    instanceRequest.spriteAlphaMultiplierAddress = (u32)gEfxPoolSharedEfxAlphaFactor;
    EfxPool_CreateInstance(&instanceRequest);
    EfxElement_SetSceneActorCaptureEnabled(0);
}

void EfxPool_RequestSharedEfxFadeOut(void)
{
    if (gEfxPoolSharedMagicResourceHandle.resourceControl.sharedEfxHandle == 0) {
        return;
    }
    gEfxPoolSharedMagicResourceHandle.resourceControl.fadeOutRequested = 1;
    EfxElement_SetSceneActorCaptureEnabled(1);
}

BOOL EfxPool_PollSharedEfxFadeOut(void)
{
    s8 alphaFactor;

    if (gEfxPoolSharedMagicResourceHandle.resourceControl.sharedEfxHandle == 0) {
        return 1;
    }
    if (gEfxPoolSharedMagicResourceHandle.resourceControl.fadeOutRequested != 0) {
        alphaFactor = gEfxPoolResourceHeapOverrideIds[0].sharedEfxAlphaFactor - 4;
        if (alphaFactor <= 0) {
            gEfxPoolResourceHeapOverrideIds[0].sharedEfxAlphaFactor = 0;
            EfxPool_RequestReleaseThunk(gEfxPoolSharedMagicResourceHandle.resourceControl.sharedEfxHandle);
            gEfxPoolSharedMagicResourceHandle.resourceControl.sharedEfxHandle = 0;
            gEfxPoolSharedMagicResourceHandle.resourceControl.fadeOutRequested = 0;
            return 1;
        }
        gEfxPoolResourceHeapOverrideIds[0].sharedEfxAlphaFactor = alphaFactor;
    }
    return 0;
}

#pragma opt_strength_reduction off
void EfxPool_RequestSharedResourceCleanup(void)
{
    EfxActorPaletteTransition *transitionEntry;
    s32 i;

    if (gEfxPoolSharedMagicResourceHandle.resourceControl.resourceCleanupRequested != 0) {
        return;
    }
    gEfxPoolSharedMagicResourceHandle.resourceControl.resourceCleanupRequested = 1;
    if (gEfxPoolSharedMagicResourceHandle.resourceControl.sharedEfxHandle != 0) {
        EfxElement_SetSceneActorCaptureEnabled(1);
        gEfxPoolResourceHeapOverrideIds[0].sharedEfxAlphaFactor = 0;
        EfxPool_RequestReleaseThunk(gEfxPoolSharedMagicResourceHandle.resourceControl.sharedEfxHandle);
        gEfxPoolSharedMagicResourceHandle.resourceControl.sharedEfxHandle = 0;
        gEfxPoolSharedMagicResourceHandle.resourceControl.fadeOutRequested = 0;
    }
    if (gEfxPoolEntryAndLoadStatePrefix.activeTail != 0) {
        EfxPool_RequestReleaseThunk(gEfxPoolEntryAndLoadStatePrefix.activeTail->handle.value);
    }
    EfxAudio_RequestArchiveReleaseAll();
    MI_CpuFill8(&gEfxSceneActorAlphaTransitionPhaseStorage, 0, 0x38);
    i = 0;
    goto cond;
body:
    transitionEntry = &gEfxFirstActorPaletteTransitionByteCount[i];
    if (transitionEntry->steps != 0) {
        Mem_FreeAny((u32)transitionEntry->steps);
        transitionEntry->steps = 0;
    }
    if (transitionEntry->values != 0) {
        Mem_FreeAny((u32)transitionEntry->values);
        transitionEntry->values = 0;
    }
    if (transitionEntry->paletteColors != 0) {
        Mem_FreeAny((u32)transitionEntry->paletteColors);
        transitionEntry->paletteColors = 0;
    }
    MI_CpuFill8(transitionEntry, 0, 0x14);
    i++;
cond:
    if (i < 0x12) goto body;
    MI_CpuFill8(&gEfxScenePaletteTransitionControlStorage, 0, 0x424);
}
#pragma opt_strength_reduction reset


BOOL EfxPool_PollSharedResourceCleanup(void)
{
    if (gEfxPoolSharedMagicResourceHandle.resourceControl.resourceCleanupRequested == 0) {
        return 1;
    }
    gEfxPoolSharedMagicResourceHandle.resourceControl.resourceCleanupRequested = 0;
    EfxPool_RequestSharedResourceCleanup();
    if (gEfxPoolEntryAndLoadStatePrefix.resourceLoadActive != 0) {
        return 0;
    }
    if (EfxAudio_IsArchiveReleaseFinished() == 0) {
        return 0;
    }
    gEfxPoolSharedMagicResourceHandle.resourceControl.resourceCleanupRequested = 0;
    return 1;
}

void EfxPool_ApplyDirectionFlags(u32 *instanceFlags, u32 direction)
{
    switch (direction) {
    case 0:
        break;
    case 1:
        *instanceFlags |= 4;
        break;
    case 2:
        *instanceFlags |= 2;
        break;
    case 3:
        *instanceFlags |= 6;
        break;
    }
}


#pragma opt_propagation off
BOOL EfxPool_StartSequence(u32 handle, s32 sequenceSelector)
{
    EfxPoolEntry *entry;

    if (sequenceSelector <= 0) {
        return 0;
    }
    if (sequenceSelector >= 11) {
        return 0;
    }
    entry = EfxPool_FindEntry(handle);
    if (entry == 0) {
        return 0;
    }
    if (entry->instance == 0) {
        return 0;
    }
    { s32 sequenceStartResult; sequenceStartResult = Efx_StartInstanceSequence(entry->instance, sequenceSelector) == 0 ? 0 : (sequenceStartResult = 0, 1); return sequenceStartResult; }
}
#pragma opt_propagation reset

u32 EfxPool_GetHandleStatus(u32 handle)
{
    EfxPoolEntry *entry;
    EfxPoolInstanceView *instance;

    entry = EfxPool_FindEntry(handle);
    if (entry == 0) {
        return 0;
    }
    switch (entry->state) {
    case 0:
        return 0;
    case 2:
    case 3:
    case 4:
    case 8:
        return 1;
    case 5:
        return 2;
    case 7:
        return 5;
    }
    instance = entry->instance;
    if (instance == 0) {
        return 0;
    }
    if ((((u32)instance->h1f2 << 23) >> 31) == 0) {
        return 1;
    }
    switch (instance->playbackState) {
    case 0:
        return 4;
    case 1:
        return 3;
    case 2:
        return 3;
    case 3:
        return 5;
    case 4:
        return 4;
    case 5:
        return 4;
    case 6:
        return 4;
    }
    return 1;
}

extern u32 EfxPool_RequestRelease(u32);

u32 EfxPool_RequestReleaseThunk(u32 handle)
{
    return EfxPool_RequestRelease(handle);
}

#pragma optimization_level 3


u32 EfxPool_TryReleaseInstance(EfxPoolInstanceView *instance)
{
    EfxPoolEntry *entry;
    EfxPoolEntry *nextEntry;

    if (instance->releaseDeferralCallsRemaining != 0) {
        instance->releaseDeferralCallsRemaining = instance->releaseDeferralCallsRemaining - 1;
        return 0;
    }
    entry = gEfxPoolEntryAndLoadStatePrefix.activeHead;
    goto cond;
body:
    nextEntry = entry->next;
    if (entry->instance == instance) {
        if (instance->b1f1 != instance->attachmentCount) {
            goto lc;
lb:
            instance->b1f1++;
lc:
            if (instance->b1f1 != instance->attachmentCount) goto lb;
        }
        Efx_ReleaseResourceGroup(entry->resourceGroup);
        if (entry->prev != 0) {
            entry->prev->next = entry->next;
        } else {
            gEfxPoolEntryAndLoadStatePrefix.activeHead = entry->next;
        }
        if (entry->next != 0) {
            entry->next->prev = entry->prev;
        } else {
            gEfxPoolEntryAndLoadStatePrefix.activeTail = entry->prev;
        }
        entry->prev = 0;
        entry->next = gEfxPoolEntryAndLoadStatePrefix.freeHead;
        if (gEfxPoolEntryAndLoadStatePrefix.freeHead != 0) {
            gEfxPoolEntryAndLoadStatePrefix.freeHead->prev = entry;
        }
        entry->handle.value &= 0xf000003f;
        entry->instance = 0;
        gEfxPoolEntryAndLoadStatePrefix.freeHead = entry;
    }
    entry = nextEntry;
cond:
    if (entry != 0) goto body;
    return 1;
}
#pragma optimization_level reset


extern u32 Efx_GetResourceFileSize(u32, u32);
extern u32 Efx_AcquireLoadRequest(void);
extern s32 Efx_StartLoadRequest(u32, u32, u32, u32);

u32 EfxPool_BeginResourceLoad(EfxPoolEntry *entry)
{
    if (gEfxPoolEntryAndLoadStatePrefix.resourceLoadActive != 0) {
        entry->state = 1;
        return 1;
    }
    entry->resourceByteCount = Efx_GetResourceFileSize(entry->resourceKind, entry->resourceId);
    entry->loadRequestIndex = Efx_AcquireLoadRequest();
    if (Efx_StartLoadRequest(entry->resourceKind, entry->resourceId, entry->resourceByteCount, entry->loadRequestIndex) == 0) {
        entry->sequenceResourceIndex = 1;
    }
    entry->state = 2;
    gEfxPoolEntryAndLoadStatePrefix.resourceLoadActive = 1;
    return 1;
}

#pragma opt_strength_reduction off

typedef struct {
    u8 path[0x100];
} EfxArchivePathBuffer;

extern u8 gEfxAudioArchivePathTemplateStorage[];
extern u8 gEfxAudioCommonArchiveSkipTag[];
extern u8 gEfxAudioEventArchiveSkipTag[];
extern u8 gEfxAudioSumnArchiveSkipTag[];
extern s32 strstr(u8 *, u8 *);
extern void strcat(u8 *, u8 *);

void EfxPool_ImportLoadedResource(EfxPoolEntry *entry)
{
    u32 commandResourceIndex;
    u32 commandEntryIndex;
    EfxSequenceResourceDescriptor *sequenceResource;
    EfxCommandResource *commandResource;
    u32 timedEventIndex;
    EfxResourceGroup prototype;
    EfxArchivePathBuffer archivePath;
    EfxCommandEntryPrefix *commandEntry;
    EfxTimedCommandEntry *timedEntry;
    EfxTimedEventRecord *timedEvent;

    if (entry->resourceKind == 5) {
        Mem_SetAllocMode(5);
    }
    MI_CpuFill8(&prototype, 0, sizeof(prototype));
    prototype.typeIndex = 1;
    prototype.resourceId = entry->resourceId;
    entry->resourceGroup = Efx_CreateResourceGroup(&prototype);
    if (Efx_ParseResource(Efx_GetLoadBuffer(entry->loadRequestIndex), (s32)entry->resourceByteCount) == 0) {
        Efx_ResetLoadRequest(entry->loadRequestIndex);
        if (entry->resourceKind == 5) {
            Mem_ResetAllocMode();
        }
        entry->state = 4;
        return;
    }
    Efx_ResetLoadRequest(entry->loadRequestIndex);
    commandResourceIndex = 0;
    entry->state = 8;
    sequenceResource = gEfxCurrentSequenceResourceTable->descriptors[entry->sequenceResourceIndex];
    goto ci;
bi:
    commandResource = sequenceResource->commandResources[commandResourceIndex];
    if (commandResource != 0) {
        commandEntryIndex = 0;
        goto cj;
bj:
        commandEntry = commandResource->entries[commandEntryIndex];
        if (commandEntry != 0 && commandEntry->kind == 2) {
            timedEntry = (EfxTimedCommandEntry *)commandEntry;
            timedEventIndex = 0;
            goto ck;
bk:
            timedEvent = &timedEntry->events[timedEventIndex];
            if (timedEvent->opcode == 5 && timedEvent->archivePlayer == 0 && timedEvent->sequenceNumber != 0) {
                archivePath = *(EfxArchivePathBuffer *)gEfxAudioArchivePathTemplateStorage;
                if (strstr((u8 *)timedEvent->archiveName, gEfxAudioCommonArchiveSkipTag) == 0
                    && strstr((u8 *)timedEvent->archiveName, gEfxAudioEventArchiveSkipTag) == 0
                    && strstr((u8 *)timedEvent->archiveName, gEfxAudioSumnArchiveSkipTag) == 0) {
                    strcat(archivePath.path, (u8 *)timedEvent->archiveName);
                    EfxAudio_RetainArchive(&timedEvent->archivePlayer, archivePath.path, 0);
                }
            }
            timedEventIndex++;
ck:
            if (timedEventIndex < timedEntry->header.eventCount) goto bk;
        }
        commandEntryIndex++;
cj:
        if (commandEntryIndex < commandResource->header.entryLimit) goto bj;
    }
    commandResourceIndex++;
ci:
    if (commandResourceIndex < 0x10) goto bi;
    if (entry->resourceKind == 5) {
        Mem_ResetAllocMode();
    }
}
#pragma opt_strength_reduction reset


extern s32 Efx_PollLoadRequest(u32);
extern void Efx_CancelLoadRequest(u32);

u32 EfxPool_TryReleaseEntry(EfxPoolEntry *entry)
{
    switch (entry->state) {
    case 0:
        return 0;
    case 1:
        return 1;
    case 2:
        if (Efx_PollLoadRequest(entry->loadRequestIndex) != 0) {
            Efx_CancelLoadRequest(entry->loadRequestIndex);
            gEfxPoolEntryAndLoadStatePrefix.resourceLoadActive = 0;
            return 1;
        }
        entry->state = 4;
        return 0;
    case 3:
        Efx_CancelLoadRequest(entry->loadRequestIndex);
        gEfxPoolEntryAndLoadStatePrefix.resourceLoadActive = 0;
        return 1;
    case 4:
        return 0;
    case 5:
    case 8:
        gEfxPoolEntryAndLoadStatePrefix.resourceLoadActive = 0;
        Efx_ReleaseResourceGroup(entry->resourceGroup);
        return 1;
    case 6:
        Efx_ReleaseResourceGroup(entry->resourceGroup);
        entry->instance = 0;
        entry->state = 0;
        return 1;
    case 7:
        return 0;
    default:
        return 0;
    }
}


u32 EfxPool_TryCompleteLoadCancellation(EfxPoolEntry *entry)
{
    if (Efx_PollLoadRequest(entry->loadRequestIndex) == 0) {
        return 0;
    }
    Efx_CancelLoadRequest(entry->loadRequestIndex);
    if (entry->prev != 0) {
        entry->prev->next = entry->next;
    } else {
        gEfxPoolEntryAndLoadStatePrefix.activeHead = entry->next;
    }
    if (entry->next != 0) {
        entry->next->prev = entry->prev;
    } else {
        gEfxPoolEntryAndLoadStatePrefix.activeTail = entry->prev;
    }
    entry->prev = 0;
    entry->next = gEfxPoolEntryAndLoadStatePrefix.freeHead;
    if (gEfxPoolEntryAndLoadStatePrefix.freeHead != 0) {
        gEfxPoolEntryAndLoadStatePrefix.freeHead->prev = entry;
    }
    entry->handle.value &= 0xf000003f;
    entry->instance = 0;
    gEfxPoolEntryAndLoadStatePrefix.freeHead = entry;
    gEfxPoolEntryAndLoadStatePrefix.resourceLoadActive = 0;
    return 1;
}


typedef struct {
    u8 pad[0xe4];
    u8 mapResourceLoadActive;
} EfxMapLoadGatePrefixView;

extern EfxMapLoadGatePrefixView gEfxMapHandleEntries;
extern u32 Efx_GetLoadSize(u32);
extern s32 GraphicsTransferQueue_HasNoPendingTransfersOrFrees(void);
extern u32 EfxPool_PollSoundArchiveLoads(EfxPoolEntry *);

void EfxPool_UpdateLoads(void)
{
    EfxPoolEntry *entry;
    EfxPoolEntry *nextEntry;

    entry = gEfxPoolEntryAndLoadStatePrefix.activeHead;
    goto cond;
body:
    {
        nextEntry = entry->next;
        switch (entry->state) {
        case 1:
            if (gEfxMapHandleEntries.mapResourceLoadActive == 0 && gEfxPoolEntryAndLoadStatePrefix.resourceLoadActive == 0) {
                EfxPool_BeginResourceLoad(entry);
            }
            break;
        case 2:
            if (Efx_PollLoadRequest(entry->loadRequestIndex) != 0) {
                entry->resourceByteCount = Efx_GetLoadSize(entry->loadRequestIndex);
                if (entry->resourceByteCount == 0xc60) {
                    entry->sequenceResourceIndex = 1;
                }
                entry->state = 3;
            }
            break;
        case 3:
            EfxPool_ImportLoadedResource(entry);
            break;
        case 4:
            EfxPool_TryCompleteLoadCancellation(entry);
            break;
        case 8:
            if (GraphicsTransferQueue_HasNoPendingTransfersOrFrees() != 0) {
                if (EfxPool_PollSoundArchiveLoads(entry) != 0) {
                    entry->state = 5;
                    gEfxPoolEntryAndLoadStatePrefix.resourceLoadActive = 0;
                }
            }
            break;
        }
        entry = nextEntry;
    }
cond:
    if (entry != 0) goto body;
}

void EfxPool_SetPlaybackState(u32 handle, u8 playbackState)
{
    EfxPoolInstanceView *instance = EfxPool_FindEntry(handle)->instance;

    u32 previousPlaybackState = instance->playbackState;

    if (previousPlaybackState != 0 && previousPlaybackState != 1) goto end;
    instance->playbackState = playbackState;
end:
    return;
}

void EfxPool_SetDrawingSuppressed(u32 handle, s32 suppress)
{
    EfxPoolEntry *entry = EfxPool_FindEntry(handle);

    if (suppress == 0) {
        ((EfxPoolInstanceView *)entry->instance)->w228 &= ~0x80;
    } else {
        ((EfxPoolInstanceView *)entry->instance)->w228 |= 0x80;
    }
}

#pragma opt_strength_reduction off

u32 Efx_ReserveTrackedInstanceSlot(u32 sequenceResourceIndex)
{
    s32 trackedSequenceIndex;
    EfxTrackedSequenceEntry *entry;

    trackedSequenceIndex = 0;
    goto cond;
body:
    entry = &gEfxTrackedSequenceEntries[trackedSequenceIndex];
    if (entry->state == 0) {
        entry->state = 1;
        entry->sequenceResourceIndex = sequenceResourceIndex;
        return 1;
    }
    trackedSequenceIndex++;
cond:
    if (trackedSequenceIndex < 4) goto body;
    return 0;
}
#pragma opt_strength_reduction reset

typedef struct {
    u32 pad[2];
    EfxPoolInstanceView *instance;
} EfxSequenceSupportCommonEntryView;

extern EfxSequenceSupportCommonEntryView *EfxCommon_FindHandleEntry(u32);

u32 Efx_IsSequenceSelectorSupported(s32 lookupKind, u32 effectHandle, u32 sequenceSelector)
{
    EfxPoolInstanceView *instance;

    switch (lookupKind) {
    case 0:
        instance = EfxCommon_FindHandleEntry(effectHandle)->instance;
        break;
    case 1:
    case 3:
        instance = EfxPool_FindEntry(effectHandle)->instance;
        break;
    }
    return sequenceSelector <= instance->resourceGroup->sequenceResources[instance->sequenceResourceIndex]->sequenceSelectorLimit;
}

/* From here on the resource data has a complete type; the functions above
   were compiled against an array of unknown extent, and both forms are
   needed for their code to match. */
extern EfxResourceDataView gEfxPoolResourceHeapOverrideIds[1];

u32 Efx_BeginCurrentResourceLoad(u32 kind, u16 a1, u32 sequenceResourceIndex)
{
    if (gEfxPoolSharedMagicResourceHandle.resourceControl.currentResourceHandle != 0) {
        return 0;
    }
    switch (kind) {
    case 0:
        gEfxPoolResourceHeapOverrideIds[0].currentResourceKind = 0;
        return Efx_ReserveTrackedInstanceSlot(a1);
    case 1:
    case 3:
        gEfxPoolSharedMagicResourceHandle.resourceControl.currentResourceHandle = EfxPool_CreateLoadRequest(kind, a1, sequenceResourceIndex);
#ifdef BUGFIX
        if (gEfxPoolSharedMagicResourceHandle.resourceControl.currentResourceHandle == 0) {
            gEfxPoolResourceHeapOverrideIds[0].currentResourceKind = 0;
            return 0;
        }
#else
        //! @bug A full pool returns handle zero and leaves the event waiting indefinitely.
#endif
        break;
    default:
        return 0;
    }
    gEfxPoolSharedMagicResourceHandle.resourceControl.skipCompletionWait = 0;
    gEfxPoolResourceHeapOverrideIds[0].currentResourceKind = kind;
    gEfxPoolSharedMagicResourceHandle.resourceControl.currentSequenceSelector = 0;
    MI_CpuFill8(gEfxFirstAttachmentTileKey.bytes, 0, 0x18);
    return 1;
}

BOOL Efx_IsCurrentResourceReady(void)
{
    if (gEfxPoolResourceHeapOverrideIds[0].currentResourceKind == 0) {
        return 1;
    }
    return Efx_GetHandleStatus(gEfxPoolSharedMagicResourceHandle.resourceControl.currentResourceHandle) == 2;
}

#pragma opt_strength_reduction off
#pragma opt_lifetimes off

extern void Map_PauseAllTextureAnimations(void);
extern void EfxCommon_SetSequenceArguments(u32, u8, u8);

u32 Efx_CreateRequestedCurrentOrTrackedInstance(EfxInstanceCreationRequest *request)
{
    u8 initialDataBuffer[12];
    EfxPoolInstanceRequest initialDataRequest;
    EfxPoolInstanceRequest coordinateRequest;
    s32 i;
    EfxTrackedSequenceEntry *trackedEntry;

    Map_PauseAllTextureAnimations();
    if (request->useTrackedSlot != 0) {
        i = 0;
        goto c0;
b0:
        {
            trackedEntry = &gEfxTrackedSequenceEntries[i];
            if (trackedEntry->state == 1) {
                trackedEntry->state = 2;
                trackedEntry->trackingKey = request->trackingKey;
                if (request->creationMode == 1) {
                    i = 0;
                    goto c1;
b1:
                    initialDataBuffer[i] = request->payload[i];
                    i++;
c1:
                    if (i < request->countOrTileX) goto b1;
                    trackedEntry->instanceHandle = EfxCommon_CreateInstance(request->primaryBattleSlot,
                        initialDataBuffer, request->countOrTileX, trackedEntry->sequenceResourceIndex);
                } else if (request->creationMode == 2) {
                    trackedEntry->instanceHandle = EfxCommon_CreateInstance(request->primaryBattleSlot, 0, 0, trackedEntry->sequenceResourceIndex);
                    EfxCommon_SetSequenceArguments(trackedEntry->instanceHandle, request->countOrTileX, request->payload[0]);
                }
                return 1;
            }
            i++;
        }
c0:
        if (i < 4) goto b0;
        return 0;
    }
    if (gEfxPoolSharedMagicResourceHandle.resourceControl.currentResourceHandle == 0) {
        return 0;
    }
    if (gEfxPoolResourceHeapOverrideIds[0].currentResourceKind != 0) {
        if (Efx_GetHandleStatus(gEfxPoolSharedMagicResourceHandle.resourceControl.currentResourceHandle) != 2) {
            return 0;
        }
    }
    gEfxPoolSharedMagicResourceHandle.resourceControl.skipCompletionWait = request->skipCompletionWait;
    if (request->creationMode == 1) {
        i = 0;
        goto c2;
b2:
        initialDataBuffer[i] = request->payload[i];
        i++;
c2:
        if (i < request->countOrTileX) goto b2;
        switch (gEfxPoolResourceHeapOverrideIds[0].currentResourceKind) {
        case 0:
            gEfxPoolSharedMagicResourceHandle.resourceControl.currentResourceHandle = EfxCommon_CreateInstance(
                request->primaryBattleSlot, initialDataBuffer, request->countOrTileX,
                gEfxPoolSharedMagicResourceHandle.resourceControl.currentResourceHandle);
            return 1;
        case 1:
        case 3:
            MI_CpuFill8(&initialDataRequest, 0, 0x30);
            initialDataRequest.primaryBattleSlot = request->primaryBattleSlot;
            initialDataRequest.initialDataAddress = (u32)initialDataBuffer;
            initialDataRequest.initialDataSize = request->countOrTileX;
            initialDataRequest.handle = gEfxPoolSharedMagicResourceHandle.resourceControl.currentResourceHandle;
            EfxPool_CreateInstance(&initialDataRequest);
            return 1;
        }
    } else if (request->creationMode == 2) {
        switch (gEfxPoolResourceHeapOverrideIds[0].currentResourceKind) {
        case 0:
            gEfxPoolSharedMagicResourceHandle.resourceControl.currentResourceHandle = EfxCommon_CreateInstance(request->primaryBattleSlot, 0, 0, gEfxPoolSharedMagicResourceHandle.resourceControl.currentResourceHandle);
            EfxCommon_SetSequenceArguments(gEfxPoolSharedMagicResourceHandle.resourceControl.currentResourceHandle,
                request->countOrTileX, request->payload[0]);
            return 1;
        case 1:
        case 3:
            MI_CpuFill8(&coordinateRequest, 0, 0x30);
            coordinateRequest.primaryBattleSlot = request->primaryBattleSlot;
            coordinateRequest.cameraFocusTileX = request->countOrTileX;
            coordinateRequest.cameraFocusTileY = request->payload[0];
            coordinateRequest.handle = gEfxPoolSharedMagicResourceHandle.resourceControl.currentResourceHandle;
            EfxPool_CreateInstance(&coordinateRequest);
            return 1;
        }
    }
    return 0;
}
#pragma opt_lifetimes reset
#pragma opt_strength_reduction reset

extern u32 Efx_RequestCurrentHandleReleaseAndReset(void);
extern u32 EfxCommon_TryReleaseTrackedSequenceByKey(u32 trackingKey);
extern u32 Efx_StartHandleSequence(u32 handle, u32 sequenceSelector);
extern void Map_ResumeAllTextureAnimations(void);

u32 Efx_StartCurrentResourceSequence(u32 sequenceSelector)
{
    if (Efx_IsSequenceSelectorSupported(gEfxPoolResourceHeapOverrideIds[0].currentResourceKind, gEfxPoolSharedMagicResourceHandle.resourceControl.currentResourceHandle, sequenceSelector) == 0) {
        return 0;
    }
    gEfxPoolSharedMagicResourceHandle.resourceControl.currentSequenceSelector = sequenceSelector;
    return Efx_StartHandleSequence(gEfxPoolSharedMagicResourceHandle.resourceControl.currentResourceHandle, sequenceSelector);
}

BOOL Efx_PollCurrentPlaybackComplete(void)
{
    if (gEfxPoolSharedMagicResourceHandle.resourceControl.currentResourceHandle == 0) {
        return 0;
    }
    if (gEfxPoolSharedMagicResourceHandle.resourceControl.skipCompletionWait == 1) {
        return 1;
    }
    if (Efx_GetHandleStatus(gEfxPoolSharedMagicResourceHandle.resourceControl.currentResourceHandle) == 5) {
        Efx_RequestCurrentHandleReleaseAndReset();
        return 1;
    }
    if (gEfxPoolSharedMagicResourceHandle.resourceControl.currentSequenceSelector != 0) {
        if (Efx_IsHandleSequenceActive(gEfxPoolSharedMagicResourceHandle.resourceControl.currentResourceHandle, gEfxPoolSharedMagicResourceHandle.resourceControl.currentSequenceSelector) == 0) {
            return 1;
        }
    }
    return 0;
}

u32 Efx_RequestCurrentHandleReleaseAndReset(void)
{
    if (gEfxPoolSharedMagicResourceHandle.resourceControl.currentResourceHandle == 0) {
        return 1;
    }
    if (Efx_GetHandleStatus(gEfxPoolSharedMagicResourceHandle.resourceControl.currentResourceHandle) != 0) {
        Efx_RequestHandleRelease(gEfxPoolSharedMagicResourceHandle.resourceControl.currentResourceHandle);
    }
    gEfxPoolSharedMagicResourceHandle.resourceControl.currentResourceHandle = 0;
    gEfxPoolSharedMagicResourceHandle.resourceControl.skipCompletionWait = 0;
    gEfxPoolSharedMagicResourceHandle.resourceControl.currentSequenceSelector = 0;
    MI_CpuFill8(gEfxFirstAttachmentTileKey.bytes, 0, 0x18);
    Map_ResumeAllTextureAnimations();
    return 1;
}

void Efx_SetCurrentResourcePositionOffset(s16 worldOffsetX, s16 worldOffsetHeight, s16 worldOffsetZ)
{
    EfxPoolEntry *entry;
    u32 currentResourceHandle = gEfxPoolSharedMagicResourceHandle.resourceControl.currentResourceHandle;

    if (currentResourceHandle == 0) {
        return;
    }
    if (gEfxPoolResourceHeapOverrideIds[0].currentResourceKind != 1 && gEfxPoolResourceHeapOverrideIds[0].currentResourceKind != 3) {
        return;
    }
    entry = EfxPool_FindEntry(currentResourceHandle);
    ((EfxPoolInstanceView *)entry->instance)->w228 |= 8;
    ((EfxPoolInstanceView *)entry->instance)->resourceOffsetWorldX = worldOffsetX;
    ((EfxPoolInstanceView *)entry->instance)->resourceOffsetWorldHeight = worldOffsetHeight;
    ((EfxPoolInstanceView *)entry->instance)->resourceOffsetWorldZ = worldOffsetZ;
}

void Efx_GetCurrentResourcePositionOffset(s16 *worldOffsetXOut, s16 *worldOffsetHeightOut, s16 *worldOffsetZOut)
{
    EfxPoolEntry *entry;

    if (gEfxPoolResourceHeapOverrideIds[0].currentResourceKind != 1 && gEfxPoolResourceHeapOverrideIds[0].currentResourceKind != 3) {
        return;
    }
    entry = EfxPool_FindEntry(gEfxPoolSharedMagicResourceHandle.resourceControl.currentResourceHandle);
    if (worldOffsetXOut != 0) {
        *worldOffsetXOut = ((EfxPoolInstanceView *)entry->instance)->resourceOffsetWorldX;
    }
    if (worldOffsetHeightOut != 0) {
        *worldOffsetHeightOut = ((EfxPoolInstanceView *)entry->instance)->resourceOffsetWorldHeight;
    }
    if (worldOffsetZOut != 0) {
        *worldOffsetZOut = ((EfxPoolInstanceView *)entry->instance)->resourceOffsetWorldZ;
    }
}

#pragma opt_strength_reduction off

u32 EfxPool_AppendAttachmentTile(u32 attachmentKey, u8 tileX, u8 tileY)
{
    s32 attachmentTileIndex;

    if (attachmentKey == 0 || attachmentKey > 8) {
        return 0;
    }
    attachmentTileIndex = 0;
    goto cond;
body:
    if (gEfxFirstAttachmentTileKey.bytes[attachmentTileIndex * 3] == 0) {
        gEfxFirstAttachmentTileKey.bytes[attachmentTileIndex * 3] = attachmentKey;
        (gEfxFirstAttachmentTileKey.bytes + 1)[attachmentTileIndex * 3] = tileX;
        (gEfxFirstAttachmentTileKey.bytes + 2)[attachmentTileIndex * 3] = tileY;
        return 1;
    }
    attachmentTileIndex++;
cond:
    if (attachmentTileIndex < 8) goto body;
    return 0;
}
#pragma opt_strength_reduction reset

#pragma opt_strength_reduction off

void Efx_GetAttachmentTilePosition(u32 attachmentKey, u8 *tileXOut, u8 *tileYOut)
{
    s32 attachmentTileIndex;

    if (attachmentKey == 0) {
        return;
    }
    if (attachmentKey > 8) {
        return;
    }
    attachmentTileIndex = 0;
    goto cond;
body:
    if (attachmentKey == gEfxFirstAttachmentTileKey.bytes[attachmentTileIndex * 3]) {
        *tileXOut = gEfxFirstAttachmentTileX[attachmentTileIndex * 3];
        *tileYOut = gEfxAttachmentTileRecordTail[attachmentTileIndex * 3];
        return;
    }
    attachmentTileIndex++;
cond:
    if (attachmentTileIndex < 8) goto body;
    *tileXOut = 0;
    *tileYOut = 0;
}
#pragma opt_strength_reduction reset

void EfxCommon_ClearTrackedSequenceEntries(void)
{
    MI_CpuFill8(gEfxTrackedSequenceEntries, 0, 0x20);
}

#pragma opt_strength_reduction off
#pragma opt_common_subs off

u32 EfxCommon_StartTrackedSequenceByKey(u32 trackingKey, u32 sequenceSelector)
{
    s32 trackedSequenceIndex;
    EfxTrackedSequenceEntry *entry;
    u32 storedSequenceSelector;

    trackedSequenceIndex = 0;
    goto cond;
body:
    entry = &gEfxTrackedSequenceEntries[trackedSequenceIndex];
    if (entry->trackingKey == trackingKey) {
        storedSequenceSelector = entry->sequenceSelector = sequenceSelector;
        if (Efx_IsSequenceSelectorSupported(0, entry->instanceHandle, storedSequenceSelector) == 0) {
            return 0;
        }
        return Efx_StartHandleSequence(entry->instanceHandle, entry->sequenceSelector);
    }
    trackedSequenceIndex++;
cond:
    if (trackedSequenceIndex < 4) goto body;
    return 0;
}
#pragma opt_strength_reduction reset
#pragma opt_common_subs reset

#pragma opt_strength_reduction off

u32 EfxCommon_PollTrackedSequenceComplete(u32 trackingKey)
{
    s32 trackedSequenceIndex;
    EfxTrackedSequenceEntry *entry;

    trackedSequenceIndex = 0;
    goto cond;
body:
    entry = &gEfxTrackedSequenceEntries[trackedSequenceIndex];
    if (entry->trackingKey == trackingKey) {
        if (Efx_GetHandleStatus(entry->instanceHandle) == 5) {
            EfxCommon_TryReleaseTrackedSequenceByKey(trackingKey);
            return 1;
        }
        return Efx_IsHandleSequenceActive(entry->instanceHandle, entry->sequenceSelector) == 0;
    }
    trackedSequenceIndex++;
cond:
    if (trackedSequenceIndex < 4) goto body;
    return 0;
}
#pragma opt_strength_reduction reset

#pragma opt_strength_reduction off

u32 EfxCommon_TryReleaseTrackedSequenceByKey(u32 trackingKey)
{
    s32 trackedSequenceIndex;
    EfxTrackedSequenceEntry *entry;
    s32 handleStatus;

    trackedSequenceIndex = 0;
    goto cond;
body:
    entry = &gEfxTrackedSequenceEntries[trackedSequenceIndex];
    if (entry->trackingKey == trackingKey) {
        handleStatus = Efx_GetHandleStatus(entry->instanceHandle);
        if (handleStatus != 0 && handleStatus != 3 && handleStatus != 5) {
            return 0;
        }
        if (handleStatus != 0) {
            Efx_RequestHandleRelease(entry->instanceHandle);
        }
        MI_CpuFill8(entry, 0, 8);
        return 1;
    }
    trackedSequenceIndex++;
cond:
    if (trackedSequenceIndex < 4) goto body;
    return 1;
}
#pragma opt_strength_reduction reset

// linker-alias: gEfxPoolSharedTileInitialByteStorage gEfxPoolSharedMagicResourceHandle 0x4 .bss
// linker-alias: gEfxFirstAttachmentTileX gEfxPoolSharedMagicResourceHandle 0x3d .bss
// linker-alias: gEfxAttachmentTileRecordTail gEfxPoolSharedMagicResourceHandle 0x3e .bss
// linker-alias: gEfxTrackedSequenceEntries gEfxPoolSharedMagicResourceHandle 0x1c .bss
// linker-alias: gEfxFirstAttachmentTileKey gEfxPoolSharedMagicResourceHandle 0x3c .bss
#define EFX_POOL_FIELD_OFFSET(type, field) ((u32)&((type *)0)->field)
typedef char EfxPoolEntrySize[(sizeof(EfxPoolEntry) == 0x28) ? 1 : -1];
typedef char EfxPoolEntryTableSize[(sizeof(EfxPoolEntryTable) == 0x294) ? 1 : -1];
typedef char EfxPoolInitClearedByteOffset[(EFX_POOL_FIELD_OFFSET(EfxPoolEntryTable, initializationClearedByte) == 0x291) ? 1 : -1];

// linker-alias: gEfxPoolInitClearedByte gEfxPoolEntryAndLoadStatePrefix 0x291 .bss
EfxPoolEntryTable gEfxPoolEntryAndLoadStatePrefix;

EfxPoolSharedState gEfxPoolSharedMagicResourceHandle;
