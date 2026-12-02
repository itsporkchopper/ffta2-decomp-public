#include "map_projection.h"
#include "efx_attachment_slots.h"
#include "efx_audio_archive.h"
#include "efx_common.h"
#include "efx_scene_transitions.h"
#include "battle_context.h"
#include "unit_actor.h"
#include "efx_timed_event.h"
#include "efx_sequence_state.h"
#include "efx_resource_group.h"
typedef struct {
    u32 overridePending;
    u8 callbackArgumentByte;
} EfxMultiTargetSignalOverride;

EfxMultiTargetSignalOverride gEfxCommandNextMultiTargetSignalOverrideStorage;

void EfxCommand_ArmNextMultiTargetSignalOverride(u8 callbackArgumentByte) {
    gEfxCommandNextMultiTargetSignalOverrideStorage.overridePending = 1;
    gEfxCommandNextMultiTargetSignalOverrideStorage.callbackArgumentByte = callbackArgumentByte;
}

#pragma push
#pragma opt_propagation off

typedef struct {
    u8 pad0[8];
    u8 primaryBattleSlot;
    u8 pad1[3];
    u32 commandSignalContextMask;
    u8 attachmentBattleSlots[0x1a4];
    u8 pad2[0x1c];
    EfxResourceGroup *resourceGroup;
    u8 pad3[0x1ec - 0x1d4];
    u8 b1ec;
    u8 pad4[2];
    u8 attachmentCount;
    u8 pad5;
    u8 signalProgressCount;
    u16 lo1f2 : 9;
    u16 bit9 : 1;
    u16 hi1f2 : 6;
    u8 pad6[0x204 - 0x1f4];
    void (*attachmentSignalCallback)(u32, u32, u32, u32);
    u32 attachmentSignalArgument;
    void (*primarySignalCallback)(u32, u32, u32, u32);
    u32 primarySignalArgument;
    u8 pad7[0x21c - 0x214];
    u8 cameraFocusTileX;
    u8 cameraFocusTileY;
    u8 pad8[0x228 - 0x21e];
    u32 lo228 : 8;
    u32 bit8 : 1;
    u32 hi228 : 23;
} EfxInstanceTimedEventStateView;

typedef struct { u8 pad[0xa0]; u8 lo : 4; u8 bit4 : 1; u8 hi : 3; } G76;
typedef struct { u32 redFx12, greenFx12, blueFx12; } EfxPaletteRgbComponentsFx12;

extern EfxInstanceTimedEventStateView *gEfxCurrentInstance;
extern G76 gEfxContextInstanceByte3Copy;
typedef u32 Row8[8];
extern Row8 gEfxFirstActorRedTransitionStep[], gEfxFirstActorRedTransitionValue[], gEfxFirstActorGreenTransitionStep[], gEfxFirstActorGreenTransitionValue[];
extern Row8 gEfxFirstActorBlueTransitionStep[], gEfxFirstActorBlueTransitionValue[], gEfxFirstActorAlphaTransitionStep[], gEfxFirstActorAlphaTransitionValue[];
extern u8 gEfxFirstActorPaletteTransitionByteCount[], gEfxFirstActorPaletteTransitionSteps[], gEfxFirstActorPaletteTransitionValues[], gEfxFirstActorPaletteTransitionBuffer[], gEfxFirstActorPaletteTransitionState[];

extern void EfxNode_ReleaseExceptSerial(s32);
extern void Efx_CopyInstanceStateToContext(EfxInstanceTimedEventStateView *);
extern u32 Battle_GetUnitBySlotIndex(u32);
extern void EventScript_SetEffectSignaledUnit(u32);
extern void Map_ResumeAllTextureAnimations(void);
extern void Map_PauseAllTextureAnimations(void);
extern void EfxCommon_StartSequence(u32, u32);
extern s32 Efx_GetSceneRuntimeState(void);
extern void Efx_SetSceneRuntimeState(s32);
extern void Graphics_FadeToWhite(s32, s32);
extern void Graphics_FadeToBlack(s32, s32);
extern BattleContext *Battle_GetContext(void);
extern void UnitActor_SetColor(void *actor, s32 colorBgr555);
extern void UnitActor_SetAlpha(void *actor, u8 alpha);
extern u32 UnitActor_GetPaletteData(void *actorManager, void *actor, void *paletteDataOut);
extern u32 UnitActor_GetPaletteAddress(void *actor);
extern void TransferQueue_Push(u32, u32, u32, u32);
extern void UnitActor_SetPaletteUpdatesEnabled(void *, u32);
extern void Map_SetLayerColor(s32 layerIndex, s32 colorBgr555);
extern void Map_SetLayerColorIntensity(s32 layerIndex, s32 colorIntensity);
extern void Map_SetLayerColorMode(s32 layerIndex, s32 colorMode);
extern void Map_SetEnvironmentLayerAlpha(s32 layerIndex, s32 alpha);
extern u16 UnitActor_GetColor(void *);
extern void *Mem_AllocByCategory(u32, u32);
extern u32 PaletteHeap_GetMappedAddress(u32 paletteByteOffset);
extern u16 Map_GetLayerColor(s32 layerIndex);
extern u8 Map_GetEnvironmentLayerAlpha(s32 layerIndex);
extern s32 Unit_GetByBattleSlot(s32);
extern u8 *UnitActor_FindByUnit(u8 *, u32);
extern void UnitActor_GetEffectiveTilePosition(u8 *actor, u8 *tileXOut, u8 *tileYOut);
extern void MapCursor_GetTilePosition(s16 *tileXOut, s16 *tileHeightOut, s16 *tileYOut);
extern void UnitActor_GetEffectAttachmentPosition(s32 unit, s16 *positionOut);
extern void Battle_StartFourPointCameraMove(s32 destinationViewX, s32 destinationViewY, s32 stepCount);

static inline void setctx(EfxInstanceTimedEventStateView *instance)
{
    EfxResourceGroup *resourceGroup = instance->resourceGroup;
    gEfxCurrentResourceGroup = resourceGroup;
    gEfxCurrentInstance = instance;
    gEfxCurrentResourceNodeListPointerStorage = &resourceGroup->resourceNodeList;
    gEfxCurrentSequenceResourceTable = &resourceGroup->sequenceTable;
    gEfxCurrentTransformResourceTableSlot = &resourceGroup->transformResources;
    gEfxCurrentNodeResourceTableSlot = &resourceGroup->nodeResources;
    gEfxCurrentElementResourceTableSlot = &resourceGroup->elementResources;
    gEfxCurrentTransformList = (EfxTransformList *)((u8 *)instance + 0x38);
    gEfxCurrentSequenceSlots = (EfxSequenceSlots *)((u8 *)instance + 0x40);
    gEfxCurrentNodeContext = (EfxNodeContext *)((u32)instance + 0x88);
    Efx_CopyInstanceStateToContext(instance);
}

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_loop_invariants off
#ifdef __MWERKS__
s32 EfxCommand_ExecuteTimedEvents(EfxTimedCommandEntry *commandEntry, s32 a1, s32 a2, s32 playbackTimeFx12)
#else
s32 EfxCommand_ExecuteTimedEvents(EfxTimedCommandEntry *commandEntry, s32 a1, s32 a2, s32 playbackTimeFx12,
    s32 initialCursor)
#endif
{
    u32 restorePaletteSource;
#ifdef __MWERKS__
    s32 cursor;
#else
    s32 cursor = initialCursor;
#endif
    u16 *sourcePaletteColors;
    struct { s16 x, y, z; } attachmentPosition;
    s16 tileX;
    s16 tileY;
    s16 cameraFocusX;
    s16 cameraFocusY;
    s16 projectedDepth;
    s16 cursorTileHeight;
    s32 eventIndex;
    s32 playbackTime;
    UnitActor *paletteActor;
    u32 paletteActorIndex;
    EfxTimedEventRecord *event;
    u32 signaledBattleSlot;
    EfxResourceGroup *savedResourceGroup;
    EfxSequenceContext *savedSequenceContext;
    EfxCommandContext *savedCommandContext;
    EfxInstanceTimedEventStateView *savedInstance;
    void (*signalCallback)(u32, u32, u32, u32);
    s32 attachmentIndex;
    if (commandEntry->header.eventCount == 0) return 1;
    playbackTime = playbackTimeFx12 >> 12;
    eventIndex = 0;
    goto cond;
body:
    event = &commandEntry->events[eventIndex];
    if (event->triggerTick > playbackTime) goto end;
    if (event->triggerTick < playbackTime - 1) goto next;
    if (event->flags == 1) {
        if (gEfxCurrentCommandContext->attachmentContextIndex != gEfxCurrentInstance->attachmentCount - 1) goto next;
    }
    switch (event->opcode) {
    case 0x2a:
        EfxNode_ReleaseExceptSerial(-1);
        EfxTransform_ReleaseExceptCurrentAndKey(a1);
        break;
    case 3: {
        s32 attachmentCount;
        savedCommandContext = gEfxCurrentCommandContext;
        attachmentIndex = savedCommandContext->attachmentContextIndex;
        if (attachmentIndex == -1) attachmentIndex = 0;
        savedInstance = gEfxCurrentInstance;
        attachmentCount = savedInstance->attachmentCount;
        if (attachmentIndex >= attachmentCount) break;
        if (savedInstance->bit8 == 1) break;
        if (savedInstance->bit9 == 0) {
            signaledBattleSlot = savedInstance->attachmentBattleSlots[attachmentIndex];
            savedSequenceContext = gEfxCurrentSequenceContext;
            savedResourceGroup = gEfxCurrentResourceGroup;
            signalCallback = savedInstance->attachmentSignalCallback;
            if (signalCallback != 0) {
                if (attachmentCount == 1 || attachmentIndex == attachmentCount - 1) {
                    signalCallback((*(EfxInstanceTimedEventStateView *volatile *)&gEfxCurrentInstance)->attachmentSignalArgument, signaledBattleSlot, 0, attachmentCount - 1);
                } else if (gEfxCommandNextMultiTargetSignalOverrideStorage.overridePending != 0) {
                    gEfxCommandNextMultiTargetSignalOverrideStorage.overridePending = 0;
                    {
                        u32 overrideCallbackArgument = gEfxCommandNextMultiTargetSignalOverrideStorage.callbackArgumentByte;
                        signaledBattleSlot = savedInstance->attachmentBattleSlots[0];
                        /* ROM forwards r5, also used by the later palette and target loops. */
                        savedInstance->attachmentSignalCallback(savedInstance->attachmentSignalArgument, signaledBattleSlot, overrideCallbackArgument, cursor);
                    }
                } else {
                    signalCallback(savedInstance->attachmentSignalArgument, signaledBattleSlot, (&savedInstance->attachmentBattleSlots[attachmentIndex])[1], attachmentIndex);
                }
            }
            gEfxCurrentInstance = savedInstance;
            gEfxCurrentResourceGroup = savedResourceGroup;
            setctx(savedInstance);
            gEfxCurrentCommandContext = savedCommandContext;
            gEfxCurrentSequenceContext = savedSequenceContext;
            gEfxCurrentInstance->signalProgressCount++;
            EventScript_SetEffectSignaledUnit(Battle_GetUnitBySlotIndex(signaledBattleSlot));
        } else {
            if (gEfxContextInstanceByte3Copy.bit4) savedInstance->commandSignalContextMask |= Efx_AttachmentSignalBit(attachmentIndex);
            gEfxCurrentInstance->signalProgressCount++;
        }
        break;
    }
    case 4: {
        savedCommandContext = gEfxCurrentCommandContext;
        attachmentIndex = savedCommandContext->attachmentContextIndex;
        if (attachmentIndex == -1) attachmentIndex = 0;
        savedInstance = gEfxCurrentInstance;
        if (savedInstance->bit9 == 0) {
            signaledBattleSlot = savedInstance->primaryBattleSlot;
            savedSequenceContext = gEfxCurrentSequenceContext;
            savedResourceGroup = gEfxCurrentResourceGroup;
            signalCallback = savedInstance->primarySignalCallback;
            if (signalCallback != 0) signalCallback(savedInstance->primarySignalArgument, signaledBattleSlot, 0, 0);
            gEfxCurrentInstance = savedInstance;
            gEfxCurrentResourceGroup = savedResourceGroup;
            setctx(savedInstance);
            gEfxCurrentCommandContext = savedCommandContext;
            gEfxCurrentSequenceContext = savedSequenceContext;
            gEfxCurrentInstance->signalProgressCount++;
            EventScript_SetEffectSignaledUnit(Battle_GetUnitBySlotIndex(signaledBattleSlot));
        } else {
            if (gEfxContextInstanceByte3Copy.bit4) savedInstance->commandSignalContextMask |= Efx_AttachmentSignalBit(attachmentIndex);
            gEfxCurrentInstance->signalProgressCount++;
        }
        break;
    }
    case 5:
    case 0x27:
        EfxAudio_PlaySoundEvent(0, event, a1, a2, playbackTimeFx12);
        break;
    case 6: {
        s32 commandIndex, sequenceResourceIndex, commandEntryIndex, timedEventIndex;
        EfxSequenceResourceDescriptor *sequenceResource;
        EfxCommandResource *commandResource;
        EfxCommandEntryPrefix *scannedCommandEntry;
        EfxTimedCommandEntry *scannedTimedEntry;
        sequenceResourceIndex = 0;
        goto c6a;
b6a:
        sequenceResource = gEfxCurrentSequenceResourceTable->descriptors[sequenceResourceIndex];
        if (sequenceResource == 0) goto n6a;
        commandIndex = 0;
        goto c6b;
b6b:
        commandResource = sequenceResource->commandResources[commandIndex];
        if (commandResource == 0) goto n6b;
        commandEntryIndex = 0;
        goto c6c;
b6c:
        scannedCommandEntry = commandResource->entries[commandEntryIndex];
        if (scannedCommandEntry == 0) goto n6c;
        if (scannedCommandEntry->kind != 2) goto n6c;
        scannedTimedEntry = (EfxTimedCommandEntry *)scannedCommandEntry;
        timedEventIndex = 0;
        goto c6d;
b6d:
        {
            EfxTimedEventRecord *scannedEvent = &scannedTimedEntry->events[timedEventIndex];
            if (scannedEvent->opcode == 5 && scannedEvent->archivePlayer != 0 && scannedEvent->sequenceNumber != 0) {
                EfxAudio_ReleaseArchive(&scannedEvent->archivePlayer, (u8 *)scannedEvent->archiveName, 1);
            }
        }
        timedEventIndex++;
c6d:
        if (timedEventIndex < scannedTimedEntry->header.eventCount) goto b6d;
n6c:
        commandEntryIndex++;
c6c:
        if (commandEntryIndex < commandResource->header.entryLimit) goto b6c;
n6b:
        commandIndex++;
c6b:
        if (commandIndex < 0x10) goto b6b;
n6a:
        sequenceResourceIndex++;
c6a:
        if (sequenceResourceIndex < 0x80) goto b6a;
        break;
    }
    case 8:
        EfxSequence_ReleaseCommandsExceptEntry(gEfxCurrentSequenceContext, gEfxCurrentCommandContext);
        EfxTransform_ReleaseExceptCurrentAndKey(a1);
        gEfxCurrentInstance->b1ec &= ~4;
        break;
    case 10:
        Map_ResumeAllTextureAnimations();
        break;
    case 11:
        Map_PauseAllTextureAnimations();
        break;
    case 13:
        EfxCommon_StartSequence(EfxCommon_CreateInstance(gEfxCurrentInstance->primaryBattleSlot,
            gEfxCurrentInstance->attachmentBattleSlots, gEfxCurrentInstance->attachmentCount, event->argument),
            event->argument2);
        break;
    case 22:
        if (Efx_GetSceneRuntimeState() == 1) Efx_SetSceneRuntimeState(2);
        if (gEfxSceneActorAlphaTransitionPhaseStorage.actorAlphaTransitionPhase == 0 && gEfxSceneActorAlphaTransitionPhaseStorage.sceneActorAlphaFactor == 1) gEfxSceneActorAlphaTransitionPhaseStorage.actorAlphaTransitionPhase = 2;
        break;
    case 21:
        if (Efx_GetSceneRuntimeState() == 1) Efx_SetSceneRuntimeState(2);
        if (event->argument == 0) {
            BattleContext *restoreBattleContext = Battle_GetContext();
            UnitActor *restoreActor = restoreBattleContext->actorManager.activeActorHead;
            goto c21a;
b21a:
            {
                u32 restorePaletteByteCount;
                UnitActor_SetColor(restoreActor, 0x7fff);
                UnitActor_SetAlpha(restoreActor, 0x1f);
                restorePaletteByteCount = UnitActor_GetPaletteData((u8 *)&restoreBattleContext->actorManager, restoreActor, &restorePaletteSource);
                TransferQueue_Push(1, UnitActor_GetPaletteAddress(restoreActor), restorePaletteSource, restorePaletteByteCount);
                UnitActor_SetPaletteUpdatesEnabled(restoreActor, 1);
                restoreActor = restoreActor->next;
            }
c21a:
            if (restoreActor != 0) goto b21a;
            Map_SetLayerColor(0, 0x7fff);
            Map_SetLayerColorIntensity(0, 0x1f);
            Map_SetLayerColorMode(0, 0);
            Map_SetLayerColor(2, 0x7fff);
            Map_SetLayerColorIntensity(2, 0x1f);
            Map_SetLayerColorMode(2, 0);
            Map_SetLayerColor(1, 0x7fff);
            Map_SetEnvironmentLayerAlpha(1, 0x1f);
            Map_SetLayerColorIntensity(1, 0x1f);
            Map_SetLayerColorMode(1, 0);
        } else {
            BattleContext *transitionBattleContext;
            if (gEfxScenePaletteTransitionControlStorage.paletteTransitionActive) break;
            transitionBattleContext = Battle_GetContext();
            paletteActor = transitionBattleContext->actorManager.activeActorHead;
            paletteActorIndex = 0;
            goto c21b;
b21b:
            {
                u16 actorColorBgr555 = UnitActor_GetColor(paletteActor);
                s32 actorRed = actorColorBgr555 & 0x1f;
                s32 actorGreen = ((actorColorBgr555 & 0x3e0) >> 5) & 0xff;
                s32 actorBlue = ((actorColorBgr555 & 0x7c00) >> 10) & 0xff;
                s32 actorAlpha = paletteActor->alpha;
                gEfxFirstActorRedTransitionValue[paletteActorIndex][0] = actorRed << 12;
                gEfxFirstActorGreenTransitionValue[paletteActorIndex][0] = actorGreen << 12;
                gEfxFirstActorBlueTransitionValue[paletteActorIndex][0] = actorBlue << 12;
                gEfxFirstActorAlphaTransitionValue[paletteActorIndex][0] = actorAlpha << 12;
                gEfxFirstActorRedTransitionStep[paletteActorIndex][0] = ((0x1f - actorRed) << 12) / event->argument;
                gEfxFirstActorGreenTransitionStep[paletteActorIndex][0] = ((0x1f - actorGreen) << 12) / event->argument;
                gEfxFirstActorBlueTransitionStep[paletteActorIndex][0] = ((0x1f - actorBlue) << 12) / event->argument;
                gEfxFirstActorAlphaTransitionStep[paletteActorIndex][0] = ((0x1fU - actorAlpha) << 12) / event->argument;
                UnitActor_SetPaletteUpdatesEnabled(paletteActor, 0);
                *(u32 *)(gEfxFirstActorPaletteTransitionByteCount + paletteActorIndex * 0x14) = UnitActor_GetPaletteData((u8 *)&transitionBattleContext->actorManager, paletteActor, &sourcePaletteColors);
                *(void **)(gEfxFirstActorPaletteTransitionSteps + paletteActorIndex * 0x14) = Mem_AllocByCategory((*(u32 *)(gEfxFirstActorPaletteTransitionByteCount + paletteActorIndex * 0x14) * 0xc) >> 1, 2);
                *(void **)(gEfxFirstActorPaletteTransitionValues + paletteActorIndex * 0x14) = Mem_AllocByCategory((*(u32 *)(gEfxFirstActorPaletteTransitionByteCount + paletteActorIndex * 0x14) * 0xc) >> 1, 2);
                *(void **)(gEfxFirstActorPaletteTransitionBuffer + paletteActorIndex * 0x14) = Mem_AllocByCategory(*(u32 *)(gEfxFirstActorPaletteTransitionByteCount + paletteActorIndex * 0x14), 2);
                gEfxFirstActorPaletteTransitionState[paletteActorIndex * 0x14] = 0;
                TransferQueue_Push(0x24, *(u32 *)(gEfxFirstActorPaletteTransitionBuffer + paletteActorIndex * 0x14), PaletteHeap_GetMappedAddress(UnitActor_GetPaletteAddress(paletteActor)), *(u32 *)(gEfxFirstActorPaletteTransitionByteCount + paletteActorIndex * 0x14));
                cursor = 0;
                goto c21c;
b21c:
                {
                    u16 sourcePaletteColorBgr555 = sourcePaletteColors[cursor];
                    u8 paletteRed = sourcePaletteColorBgr555 & 0x1f;
                    u8 paletteGreen = (sourcePaletteColorBgr555 & 0x3e0) >> 5;
                    u8 paletteBlue = (sourcePaletteColorBgr555 & 0x7c00) >> 10;
                    ((EfxPaletteRgbComponentsFx12 *)*(u8 **)(gEfxFirstActorPaletteTransitionValues + (u32)paletteActorIndex * 0x14))[cursor].redFx12 = paletteRed << 12;
                    ((EfxPaletteRgbComponentsFx12 *)*(u8 **)(gEfxFirstActorPaletteTransitionValues + (u32)paletteActorIndex * 0x14))[cursor].greenFx12 = paletteGreen << 12;
                    ((EfxPaletteRgbComponentsFx12 *)*(u8 **)(gEfxFirstActorPaletteTransitionValues + (u32)paletteActorIndex * 0x14))[cursor].blueFx12 = paletteBlue << 12;
                    cursor++;
                }
c21c:
                if ((u32)cursor < *(u32 *)(gEfxFirstActorPaletteTransitionByteCount + paletteActorIndex * 0x14) >> 1) goto b21c;
                paletteActor = paletteActor->next;
                paletteActorIndex = (u8)(paletteActorIndex + 1);
            }
c21b:
            if (paletteActor != 0) goto b21b;
            {
                u16 layer0ColorBgr555 = Map_GetLayerColor(0);
                u8 layer0Red = layer0ColorBgr555 & 0x1f;
                u8 layer0Green = (layer0ColorBgr555 & 0x3e0) >> 5;
                u8 layer0Blue = (layer0ColorBgr555 & 0x7c00) >> 10;
                gEfxScenePaletteTransitionControlStorage.layers.components.red.layer0.valueFx12 = layer0Red << 12;
                gEfxScenePaletteTransitionControlStorage.layers.components.green.layer0.valueFx12 = layer0Green << 12;
                gEfxScenePaletteTransitionControlStorage.layers.components.blue.layer0.valueFx12 = layer0Blue << 12;
                gEfxScenePaletteTransitionControlStorage.layers.components.red.layer0.stepFx12 = ((0x1f - layer0Red) << 12) / event->argument;
                gEfxScenePaletteTransitionControlStorage.layers.components.green.layer0.stepFx12 = ((0x1f - layer0Green) << 12) / event->argument;
                gEfxScenePaletteTransitionControlStorage.layers.components.blue.layer0.stepFx12 = ((0x1f - layer0Blue) << 12) / event->argument;
            }
            {
                u16 layer2ColorBgr555 = Map_GetLayerColor(2);
                u8 layer2Red = layer2ColorBgr555 & 0x1f;
                u8 layer2Green = (layer2ColorBgr555 & 0x3e0) >> 5;
                u8 layer2Blue = (layer2ColorBgr555 & 0x7c00) >> 10;
                gEfxScenePaletteTransitionControlStorage.layers.components.red.layer2.valueFx12 = layer2Red << 12;
                gEfxScenePaletteTransitionControlStorage.layers.components.green.layer2.valueFx12 = layer2Green << 12;
                gEfxScenePaletteTransitionControlStorage.layers.components.blue.layer2.valueFx12 = layer2Blue << 12;
                gEfxScenePaletteTransitionControlStorage.layers.components.red.layer2.stepFx12 = ((0x1f - layer2Red) << 12) / event->argument;
                gEfxScenePaletteTransitionControlStorage.layers.components.green.layer2.stepFx12 = ((0x1f - layer2Green) << 12) / event->argument;
                gEfxScenePaletteTransitionControlStorage.layers.components.blue.layer2.stepFx12 = ((0x1f - layer2Blue) << 12) / event->argument;
            }
            {
                u16 layer1ColorBgr555 = Map_GetLayerColor(1);
                u8 layer1Red = layer1ColorBgr555 & 0x1f;
                u8 layer1Green = (layer1ColorBgr555 & 0x3e0) >> 5;
                u8 layer1Blue = (layer1ColorBgr555 & 0x7c00) >> 10;
                u8 layer1Alpha = Map_GetEnvironmentLayerAlpha(1);
                gEfxScenePaletteTransitionControlStorage.layers.components.red.layer1.valueFx12 = layer1Red << 12;
                gEfxScenePaletteTransitionControlStorage.layers.components.green.layer1.valueFx12 = layer1Green << 12;
                gEfxScenePaletteTransitionControlStorage.layers.components.blue.layer1.valueFx12 = layer1Blue << 12;
                gEfxScenePaletteTransitionControlStorage.layers.components.layer1Alpha.valueFx12 = layer1Alpha << 12;
                gEfxScenePaletteTransitionControlStorage.layers.components.red.layer1.stepFx12 = ((0x1f - layer1Red) << 12) / event->argument;
                gEfxScenePaletteTransitionControlStorage.layers.components.green.layer1.stepFx12 = ((0x1f - layer1Green) << 12) / event->argument;
                gEfxScenePaletteTransitionControlStorage.layers.components.blue.layer1.stepFx12 = ((0x1f - layer1Blue) << 12) / event->argument;
                gEfxScenePaletteTransitionControlStorage.layers.components.layer1Alpha.stepFx12 = ((0x1fU - layer1Alpha) << 12) / event->argument;
            }
            Map_SetLayerColorIntensity(0, 0x1f);
            Map_SetLayerColorMode(0, 0);
            Map_SetLayerColorIntensity(2, 0x1f);
            Map_SetLayerColorMode(2, 0);
            Map_SetLayerColorIntensity(1, 0x1f);
            Map_SetLayerColorMode(1, 0);
            gEfxScenePaletteTransitionControlStorage.paletteTransitionActive = 1;
            gEfxScenePaletteTransitionControlStorage.actorPaletteTransfersEnabled = 1;
            gEfxScenePaletteTransitionControlStorage.remainingTransitionAmount = event->argument;
        }
        break;
    case 0x29:
        EfxSequence_RequestReleaseOtherCommands(gEfxCurrentSequenceContext, gEfxCurrentCommandContext, (s32)event->argument);
        break;
    case 0x2b: {
        BattleContext *cameraBattleContext = Battle_GetContext();
        s32 cameraMoveStepCount = event->argument;
        if (cameraMoveStepCount == 0) cameraMoveStepCount = 1;
        switch (*(u8 *)&event->argument2) {
        case 1: {
            u8 *attachmentActor = UnitActor_FindByUnit((u8 *)&cameraBattleContext->actorManager, Unit_GetByBattleSlot(Efx_GetAttachmentBattleSlot(gEfxCurrentCommandContext->attachmentContextIndex)));
            if (attachmentActor == 0) break;
            UnitActor_GetEffectiveTilePosition(attachmentActor, (u8 *)&tileX, (u8 *)&tileY);
            Map_ProjectTileSurfacePosition(&cameraFocusX, &cameraFocusY, &projectedDepth, (u8)tileX, (u8)tileY);
            goto show;
        }
        case 2: {
            u8 *indexedAttachmentActor = UnitActor_FindByUnit((u8 *)&cameraBattleContext->actorManager, Unit_GetByBattleSlot(Efx_GetIndexedAttachmentBattleSlot(gEfxCurrentCommandContext->attachmentContextIndex)));
            if (indexedAttachmentActor == 0) break;
            UnitActor_GetEffectiveTilePosition(indexedAttachmentActor, (u8 *)&tileX, (u8 *)&tileY);
            Map_ProjectTileSurfacePosition(&cameraFocusX, &cameraFocusY, &projectedDepth, (u8)tileX, (u8)tileY);
            goto show;
        }
        case 4: {
            u8 projectedActorCount = 0;
            s32 minimumProjectedX;
            s32 maximumProjectedX;
            s32 minimumProjectedY;
            s32 maximumProjectedY;
            s32 maximumProjectedDepth;
            cursor = 0;
            goto c2b;
b2b:
            {
                s32 attachmentUnit = Unit_GetByBattleSlot(Efx_GetIndexedAttachmentBattleSlot(cursor));
                u8 *projectedActor;
                if (attachmentUnit == 0) goto n2b;
                projectedActor = UnitActor_FindByUnit((u8 *)&cameraBattleContext->actorManager, attachmentUnit);
                if (projectedActor == 0) goto n2b;
                UnitActor_GetEffectiveTilePosition(projectedActor, (u8 *)&tileX, (u8 *)&tileY);
                Map_ProjectTileSurfacePosition(&cameraFocusX, &cameraFocusY, &projectedDepth, (u8)tileX, (u8)tileY);
                if (projectedActorCount++ == 0) {
                    maximumProjectedX = cameraFocusX;
                    maximumProjectedY = cameraFocusY;
                    maximumProjectedDepth = projectedDepth;
                    minimumProjectedX = maximumProjectedX;
                    minimumProjectedY = maximumProjectedY;
                } else {
                    if (cameraFocusX < minimumProjectedX) minimumProjectedX = cameraFocusX;
                    else if (cameraFocusX > maximumProjectedX) maximumProjectedX = cameraFocusX;
                    if (cameraFocusY < minimumProjectedY) minimumProjectedY = cameraFocusY;
                    else if (cameraFocusY > maximumProjectedY) maximumProjectedY = cameraFocusY;
                    if (projectedDepth > maximumProjectedDepth) maximumProjectedDepth = projectedDepth;
                }
            }
n2b:
            cursor++;
c2b:
            if ((s32)cursor < gEfxCurrentInstance->attachmentCount) goto b2b;
            cameraFocusX = minimumProjectedX + (maximumProjectedX - minimumProjectedX) / 2;
            cameraFocusY = minimumProjectedY + (maximumProjectedY - minimumProjectedY) / 2;
            projectedDepth = maximumProjectedDepth;
            goto show;
        }
        case 5:
            tileX = gEfxCurrentInstance->cameraFocusTileX;
            tileY = gEfxCurrentInstance->cameraFocusTileY;
            if (tileX == 0xff) MapCursor_GetTilePosition(&tileX, &cursorTileHeight, &tileY);
            Map_ProjectTileSurfacePosition(&cameraFocusX, &cameraFocusY, &projectedDepth, (u8)tileX, (u8)tileY);
            goto show;
        case 6:
            UnitActor_GetEffectAttachmentPosition(Unit_GetByBattleSlot(Efx_GetAttachmentBattleSlot(gEfxCurrentCommandContext->attachmentContextIndex)), (s16 *)&attachmentPosition);
            cameraFocusX = attachmentPosition.x;
            cameraFocusY = attachmentPosition.y + 0xc;
        case 3:
        show:
            Battle_StartFourPointCameraMove(cameraFocusX - 0x80, cameraFocusY - 0x78, cameraMoveStepCount);
            break;
        }
        break;
    }
    case 26: {
        EfxSequenceContext *sequenceTiming = gEfxCurrentSequenceContext;
        s32 attachmentIntervalTicks = sequenceTiming->attachmentIntervalTicks;
        u32 lastAttachmentTickOffset = (gEfxCurrentInstance->attachmentCount - 1) * (u32)attachmentIntervalTicks;
        s32 firstAttachmentTriggerTick = sequenceTiming->descriptor->header.firstAttachmentTriggerTick;
        u32 lastAttachmentTriggerTick = firstAttachmentTriggerTick + lastAttachmentTickOffset;
        if (firstAttachmentTriggerTick > 0 && attachmentIntervalTicks > 0) {
            if (lastAttachmentTriggerTick <= event->argument) {
                sequenceTiming->descriptor->header.firstAttachmentTriggerTick = event->argument - lastAttachmentTickOffset;
                sequenceTiming = gEfxCurrentSequenceContext;
                sequenceTiming->descriptor->header.attachmentIntervalEndTick = (u32)sequenceTiming->descriptor->header.firstAttachmentTriggerTick + (u32)sequenceTiming->attachmentIntervalTicks;
            }
        }
        break;
    }
    case 28:
        Graphics_FadeToWhite(3, (u16)event->argument);
        break;
    case 29:
        Graphics_FadeToBlack(3, (u16)event->argument);
        break;
    }
next:
    eventIndex++;
cond:
    if (eventIndex < commandEntry->header.eventCount) goto body;
end:
    return 1;
}
#pragma pop
