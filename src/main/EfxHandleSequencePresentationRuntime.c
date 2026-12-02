#include "efx_resource_group.h"
#include "dual_screen_3d_state.h"
#include "efx_sequence_state.h"

typedef struct EfxInstanceView {
    u8 type;
    u8 pad01[3];
    u32 handle;
    u8 pad08[0x38 - 0x08];
    EfxTransformList transformList;
    EfxSequenceSlots sequenceSlots;
    u8 pad88[0x1d0 - 0x88];
    EfxResourceGroup *resourceGroup;
    u8 pad1d4[0x1ed - 0x1d4];
    u8 playbackState;
    u8 pad1ee[2];
    u8 sequenceResourceIndex;
    u8 pad1f1;
    u16 h1f2;
    u8 pad1f4[0x21c - 0x1f4];
    u8 b21c;
    u8 b21d;
    u8 pad21e[0x22c - 0x21e];
} EfxInstanceView;

typedef struct {
    s32 selectingSequenceWithSelector;
    s32 savedVolumePercent;
    s32 mapCutoutsDisabled;
} EfxSequenceAndPresentationControl;

typedef struct {
    u32 pad[3];
    void (*yield)(u32);
} EfxDelayTaskView;

EfxSequenceAndPresentationControl gEfxSequenceAndPresentationControlStorage;

extern void *gEfxCurrentInstance;
extern void Efx_CopyInstanceStateToContext(EfxInstanceView *instance);
extern EfxInstanceView *Efx_FindInstance(EfxInstanceView *prototype);
extern u32 EfxPool_GetHandleStatus(u32 handle);
extern u32 EfxCommon_GetHandleStatus(u32 handle);
extern u32 EfxMap_GetHandleStatus(u32 handle);
extern u32 EfxPool_RequestReleaseThunk(u32 handle);
extern void EfxCommon_ReleaseHandle(u32 handle);
extern void EfxMap_RequestReleaseThunk(u32 handle);
extern void EfxPool_SetPlaybackState(u32 handle, u32 playbackState);
extern void EfxCommon_SetPlaybackState(u32 handle, u32 playbackState);
extern void EfxPool_SetDrawingSuppressed(u32 handle, u32 suppress);
extern void EfxCommon_SetDrawingSuppressed(u32 handle, u32 suppress);
extern void Map_SetRectangleCutoutsEnabled(u32 enabled);
extern void MenuGraphics_SuspendUnitStripUpdates(void);
extern void MenuGraphics_ResumeUnitStripUpdates(void);
extern s32 AudioStream_GetVolumePercent(void);
extern void AudioStream_FadeVolumePercent(s32 stepCount, s32 targetPercent);
extern void Sound_SetBattleEffectVolumePercent(u32 percent);
extern void Sound_SetMenuEffectVolumePercent(u32 percent);
extern void EfxAux_SetSharedPlaybackBuffersSuspended(u32 suspended);
extern void EfxMapController_InterruptOrRestoreSequence(u32 interrupt, u32 b);
extern void Map_PauseAllTextureAnimations(void);
extern void Map_ResumeAllTextureAnimations(void);
extern s32 Map_HasActiveRectangleCutouts(void);
extern void Task_Create(u32 heapId, void *entryPoint, u32 stackByteCount, u32 taskId);

#pragma opt_propagation off
u32 Efx_StartInstanceSequence(EfxInstanceView *instance, u32 selector)
{
    EfxResourceGroup *resourceGroup = instance->resourceGroup;
    EfxSequenceContext *sequenceContext;
    u32 playbackState;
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
    sequenceContext = instance->sequenceSlots.sequences[0];
    if (sequenceContext == 0) {
        playbackState = instance->playbackState;
        if (playbackState != 7) goto c30;
l1:
        Efx_AttachSequenceResource(instance->sequenceResourceIndex);
        sequenceContext = gEfxCurrentSequenceSlots->sequences[0];
        if (sequenceContext == 0) return 0;
        instance->playbackState = 1;
        instance->h1f2 |= 0x400;
        goto l2;
c30:
        if (playbackState == 2) {
            if (selector != 0) gEfxSequenceAndPresentationControlStorage.selectingSequenceWithSelector = 1;
            Efx_SelectSequenceResource(instance->sequenceResourceIndex);
            gEfxSequenceAndPresentationControlStorage.selectingSequenceWithSelector = 0;
            instance->playbackState = 1;
            sequenceContext = instance->sequenceSlots.sequences[0];
            if (sequenceContext == 0) return 0;
        } else {
            if (playbackState == 1) goto l1;
            return 0;
        }
    }
l2:
    {
        EfxSequenceResourceDescriptor *descriptor = sequenceContext->descriptor;
        u8 *selectorMap = (u8 *)descriptor + 10;
        u32 commandIndex = selectorMap[selector];
        if (commandIndex == 0) return 0;
        return (u32)EfxSequence_StartCommand(sequenceContext, descriptor->commandResources[commandIndex],
            (u8)selector, instance->b21c, instance->b21d);
    }
}
#pragma opt_propagation reset

u32 Efx_IsHandleSequenceActive(u32 handle, u32 selector)
{
    EfxInstanceView prototype;
    EfxInstanceView *instance;
    EfxSequenceContext *sequenceContext;
    EfxResourceGroup *resourceGroup;
    prototype.type = (handle >> 28) & 0xf;
    prototype.handle = handle;
    instance = Efx_FindInstance(&prototype);
    if (instance == 0) return 0;
    sequenceContext = instance->sequenceSlots.sequences[0];
    if (sequenceContext == 0) return 0;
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
    return EfxSequence_IsTagActive(sequenceContext, selector & 0xff);
}

u32 Efx_GetHandleStatus(u32 handle)
{
    if (handle == 0xffffffff) {
        return DualScreen3D_GetEffectStatus();
    }
    switch ((handle >> 28) & 0xf) {
    case 1:
        return EfxPool_GetHandleStatus(handle);
    case 2:
        return EfxCommon_GetHandleStatus(handle);
    case 3:
        return EfxMap_GetHandleStatus(handle);
    default:
        return 0;
    }
}

void Efx_RequestHandleRelease(u32 handle)
{
    switch ((handle >> 28) & 0xf) {
    case 1:
        EfxPool_RequestReleaseThunk(handle);
        break;
    case 2:
        EfxCommon_ReleaseHandle(handle);
        break;
    case 3:
        EfxMap_RequestReleaseThunk(handle);
        break;
    }
}

void Efx_SetHandlePlaybackState(u32 handle, u32 playbackState)
{
    switch ((handle >> 28) & 0xf) {
    case 1:
        EfxPool_SetPlaybackState(handle, playbackState);
        break;
    case 2:
        EfxCommon_SetPlaybackState(handle, playbackState);
        break;
    }
}

void Efx_SetHandleDrawingSuppressed(u32 handle, u32 suppress)
{
    switch ((handle >> 28) & 0xf) {
    case 1:
        EfxPool_SetDrawingSuppressed(handle, suppress);
        break;
    case 2:
        EfxCommon_SetDrawingSuppressed(handle, suppress);
        break;
    }
}

void Efx_DisableMapCutoutsAfterDelayTask(EfxDelayTaskView *task)
{
    gEfxSequenceAndPresentationControlStorage.mapCutoutsDisabled = 1;
    task->yield(0x3c);
    Map_SetRectangleCutoutsEnabled(0);
}

void Efx_BeginBattlePresentationOverrides(u32 p)
{
    s32 r;
    MenuGraphics_SuspendUnitStripUpdates();
    if (p < 0x289 || p > 0x289 + 0xc) {
        r = AudioStream_GetVolumePercent();
        gEfxSequenceAndPresentationControlStorage.savedVolumePercent = r;
        AudioStream_FadeVolumePercent(0x3c, r / 2);
    } else {
        gEfxSequenceAndPresentationControlStorage.savedVolumePercent = 0x288 - 0x289;
    }
    EfxAux_SetSharedPlaybackBuffersSuspended(1);
    EfxMapController_InterruptOrRestoreSequence(1, 1);
    Map_PauseAllTextureAnimations();
    if (Map_HasActiveRectangleCutouts() != 0) {
        Task_Create(5, Efx_DisableMapCutoutsAfterDelayTask, 0x400, 0xad);
    } else {
        gEfxSequenceAndPresentationControlStorage.mapCutoutsDisabled = 0;
    }
}

void Efx_EndBattlePresentationOverrides(void)
{
    MenuGraphics_ResumeUnitStripUpdates();
    if (gEfxSequenceAndPresentationControlStorage.savedVolumePercent != -1) {
        AudioStream_FadeVolumePercent(0x3c, gEfxSequenceAndPresentationControlStorage.savedVolumePercent);
    }
    Sound_SetBattleEffectVolumePercent(0x64);
    Sound_SetMenuEffectVolumePercent(0x64);
    EfxAux_SetSharedPlaybackBuffersSuspended(0);
    EfxMapController_InterruptOrRestoreSequence(0, 1);
    Map_ResumeAllTextureAnimations();
    if (gEfxSequenceAndPresentationControlStorage.mapCutoutsDisabled == 0) return;
    gEfxSequenceAndPresentationControlStorage.mapCutoutsDisabled = 0;
    Map_SetRectangleCutoutsEnabled(1);
}
