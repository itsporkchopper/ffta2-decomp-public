#include "types.h"
#pragma opt_propagation off


typedef struct {
    u8 opcode;
    u8 b1;
    u16 triggerTick;
    u32 f4;
    u32 f8;
    u8 pad[0x30 - 0xc];
    u8 lastAttachmentOnly;
} EfxTimedEventRecordView;

typedef struct {
    u8 pad0[8];
    u8 primaryBattleSlot;
    u8 pad1[3];
    u32 commandSignalContextMask;
    u8 b10[0x1a4];
    u8 pad2[0x1c];
    u32 resourceGroup;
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

typedef struct { u8 pad[0xc]; s8 attachmentIndex; } EfxCommandAttachmentContextPrefix;
typedef struct { u8 pad[0x60]; struct { u8 pad[0x26]; s16 firstAttachmentTriggerTick; u8 pad2[2]; s16 attachmentIntervalEndTick; } *sequenceResource; u8 pad2[0xc]; s32 attachmentIntervalTicks; } EfxTimedEventSequenceTimingView;
typedef struct { u8 pad[0xa0]; u8 lo : 4; u8 bit4 : 1; u8 hi : 3; } G76;
typedef struct {
    u16 remainingTransitionAmount;
    u8 paletteTransitionActive : 1;
    u8 actorPaletteTransfersEnabled : 1;
    u8 b2rest : 6;
    u8 pad[0x3ac - 3];
    u32 layer0RedStepFx12, layer0RedValueFx12, layer2RedStepFx12, layer2RedValueFx12, layer1RedStepFx12, layer1RedValueFx12;
    u8 pad2[0x3cc - 0x3c4];
    u32 layer0GreenStepFx12, layer0GreenValueFx12, layer2GreenStepFx12, layer2GreenValueFx12, layer1GreenStepFx12, layer1GreenValueFx12;
    u8 pad3[0x3ec - 0x3e4];
    u32 layer0BlueStepFx12, layer0BlueValueFx12, layer2BlueStepFx12, layer2BlueValueFx12, layer1BlueStepFx12, layer1BlueValueFx12;
    u8 pad4[0x41c - 0x404];
    u32 layer1AlphaStepFx12, layer1AlphaValueFx12;
} EfxScenePaletteTransitionControlView;
typedef struct { u32 redFx12, greenFx12, blueFx12; } EfxPaletteRgbComponentsFx12;
typedef struct Nd { struct Nd *next; u8 pad[0x56]; u8 alpha; } Nd;

extern EfxInstanceTimedEventStateView *gEfxCurrentInstance;
extern EfxCommandAttachmentContextPrefix *gEfxCurrentCommandContext;
extern u32 gEfxCurrentSequenceContext;
extern u32 gEfxCurrentResourceGroup;
extern u32 gEfxCurrentResourceNodeListPointerStorage, gEfxCurrentSequenceResourceTable, gEfxCurrentTransformResourceTableSlot, gEfxCurrentNodeResourceTableSlot, gEfxCurrentElementResourceTableSlot;
extern u32 gEfxCurrentTransformList, gEfxCurrentSequenceSlots, gEfxCurrentNodeContext;
extern struct { u32 a; u8 b; } gEfxCommandNextMultiTargetSignalOverrideStorage;
extern u8 gEfxSceneActorAlphaTransitionPhaseStorage[];
extern G76 data_0212876c;
extern EfxScenePaletteTransitionControlView gEfxScenePaletteTransitionControlStorage;
typedef u32 Row8[8];
extern Row8 gEfxFirstActorRedTransitionStep[], gEfxFirstActorRedTransitionValue[], gEfxFirstActorGreenTransitionStep[], gEfxFirstActorGreenTransitionValue[];
extern Row8 gEfxFirstActorBlueTransitionStep[], gEfxFirstActorBlueTransitionValue[], gEfxFirstActorAlphaTransitionStep[], gEfxFirstActorAlphaTransitionValue[];
extern u8 gEfxFirstActorPaletteTransitionByteCount[], gEfxFirstActorPaletteTransitionSteps[], gEfxFirstActorPaletteTransitionValues[], gEfxFirstActorPaletteTransitionBuffer[], gEfxFirstActorPaletteTransitionState[];

extern void EfxNode_ReleaseExceptSerial(s32);
extern void EfxTransform_ReleaseExceptCurrentAndKey(s32);
extern void Efx_CopyInstanceStateToContext(EfxInstanceTimedEventStateView *);
extern u32 Battle_GetUnitBySlotIndex(u32);
extern void EventScript_SetEffectSignaledUnit(u32);
extern void EfxAudio_PlaySoundEvent(u32, EfxTimedEventRecordView *, s32, s32, s32);
extern void EfxSequence_ReleaseCommandsExceptEntry(u32, u32);
extern void Map_ResumeAllTextureAnimations(void);
extern void Map_PauseAllTextureAnimations(void);
extern u32 EfxCommon_CreateInstance(u32, u32, u32, u32);
extern void EfxCommon_StartSequence(u32, u32);
extern s32 Efx_GetSceneRuntimeState(void);
extern void Efx_SetSceneRuntimeState(s32);
extern void EfxSequence_RequestReleaseOtherCommands(u32, u32, u32);
extern void Graphics_FadeToWhite(s32, s32);
extern void Graphics_FadeToBlack(s32, s32);
extern void EfxAudio_ReleaseArchive(void *, void *, s32);
extern u8 *Battle_GetContext(void);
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
extern s32 Efx_GetAttachmentBattleSlot(s32);
extern s32 Unit_GetByBattleSlot(s32);
extern u8 *UnitActor_FindByUnit(u8 *, u32);
extern void UnitActor_GetEffectiveTilePosition(u8 *actor, u8 *tileXOut, u8 *tileYOut);
extern void Map_ProjectTileSurfacePosition(s16 *projectedXOut, s16 *projectedYOut, s16 *projectedDepthOut, u32 tileX, u32 tileY);
extern s32 Efx_GetIndexedAttachmentBattleSlot(s32);
extern void MapCursor_GetTilePosition(s16 *tileXOut, s16 *tileHeightOut, s16 *tileYOut);
extern void UnitActor_GetEffectAttachmentPosition(s32 unit, s16 *positionOut);
extern void Battle_StartFourPointCameraMove(s32 destinationViewX, s32 destinationViewY, s32 stepCount);

static inline void setctx(EfxInstanceTimedEventStateView *instance)
{
    u32 resourceGroup = instance->resourceGroup;
    gEfxCurrentResourceGroup = resourceGroup;
    gEfxCurrentInstance = instance;
    gEfxCurrentResourceNodeListPointerStorage = resourceGroup + 0x10;
    gEfxCurrentSequenceResourceTable = resourceGroup + 0x1c;
    gEfxCurrentTransformResourceTableSlot = resourceGroup + 0x220;
    gEfxCurrentNodeResourceTableSlot = resourceGroup + 0x224;
    gEfxCurrentElementResourceTableSlot = resourceGroup + 0x228;
    gEfxCurrentTransformList = (u32)instance + 0x38;
    gEfxCurrentSequenceSlots = (u32)instance + 0x40;
    gEfxCurrentNodeContext = (u32)instance + 0x88;
    Efx_CopyInstanceStateToContext(instance);
}

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_loop_invariants off
s32 EfxCommand_ExecuteTimedEvents(u8 *commandEntry, s32 a1, s32 a2, s32 playbackTimeFx12)
{
    u32 restorePaletteSource;
    s32 cursor;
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
    Nd *paletteActor;
    u32 paletteActorIndex;
    EfxTimedEventRecordView *event;
    u32 signaledBattleSlot;
    u32 savedResourceGroup;
    u32 savedSequenceContext;
    EfxCommandAttachmentContextPrefix *savedCommandContext;
    EfxInstanceTimedEventStateView *savedInstance;
    void (*signalCallback)(u32, u32, u32, u32);
    s32 attachmentIndex;
    if (commandEntry[0x10] == 0) return 1;
    playbackTime = playbackTimeFx12 >> 12;
    eventIndex = 0;
    goto cond;
body:
    event = (EfxTimedEventRecordView *)(commandEntry + 0x14 + eventIndex * 0x34);
    if (event->triggerTick > playbackTime) goto end;
    if (event->triggerTick < playbackTime - 1) goto next;
    if (event->lastAttachmentOnly == 1) {
        if (gEfxCurrentCommandContext->attachmentIndex != gEfxCurrentInstance->attachmentCount - 1) goto next;
    }
    switch (event->opcode) {
    case 0x2a:
        EfxNode_ReleaseExceptSerial(-1);
        EfxTransform_ReleaseExceptCurrentAndKey(a1);
        break;
    case 3: {
        s32 attachmentCount;
        savedCommandContext = gEfxCurrentCommandContext;
        attachmentIndex = savedCommandContext->attachmentIndex;
        if (attachmentIndex == -1) attachmentIndex = 0;
        savedInstance = gEfxCurrentInstance;
        attachmentCount = savedInstance->attachmentCount;
        if (attachmentIndex >= attachmentCount) break;
        if (savedInstance->bit8 == 1) break;
        if (savedInstance->bit9 == 0) {
            signaledBattleSlot = savedInstance->b10[attachmentIndex];
            savedSequenceContext = gEfxCurrentSequenceContext;
            savedResourceGroup = gEfxCurrentResourceGroup;
            signalCallback = savedInstance->attachmentSignalCallback;
            if (signalCallback != 0) {
                if (attachmentCount == 1 || attachmentIndex == attachmentCount - 1) {
                    signalCallback((*(EfxInstanceTimedEventStateView *volatile *)&gEfxCurrentInstance)->attachmentSignalArgument, signaledBattleSlot, 0, attachmentCount - 1);
                } else if (gEfxCommandNextMultiTargetSignalOverrideStorage.a != 0) {
                    gEfxCommandNextMultiTargetSignalOverrideStorage.a = 0;
                    {
                        u32 bb = gEfxCommandNextMultiTargetSignalOverrideStorage.b;
                        signaledBattleSlot = savedInstance->b10[0];
                        /* ROM forwards r5, also used by the later palette and target loops. */
                        savedInstance->attachmentSignalCallback(savedInstance->attachmentSignalArgument, signaledBattleSlot, bb, cursor);
                    }
                } else {
                    signalCallback(savedInstance->attachmentSignalArgument, signaledBattleSlot, (&savedInstance->b10[attachmentIndex])[1], attachmentIndex);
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
            if (data_0212876c.bit4) savedInstance->commandSignalContextMask |= 1 << attachmentIndex;
            gEfxCurrentInstance->signalProgressCount++;
        }
        break;
    }
    case 4: {
        savedCommandContext = gEfxCurrentCommandContext;
        attachmentIndex = savedCommandContext->attachmentIndex;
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
            if (data_0212876c.bit4) savedInstance->commandSignalContextMask |= 1 << attachmentIndex;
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
        u8 *sequenceResource, *commandResource, *scannedCommandEntry;
        sequenceResourceIndex = 0;
        goto c6a;
b6a:
        sequenceResource = (((u8 **)gEfxCurrentSequenceResourceTable) + sequenceResourceIndex)[1];
        if (sequenceResource == 0) goto n6a;
        commandIndex = 0;
        goto c6b;
b6b:
        commandResource = (((u8 **)sequenceResource) + commandIndex)[0xb];
        if (commandResource == 0) goto n6b;
        commandEntryIndex = 0;
        goto c6c;
b6c:
        scannedCommandEntry = (((u8 **)commandResource) + commandEntryIndex)[5];
        if (scannedCommandEntry == 0) goto n6c;
        if (scannedCommandEntry[1] != 2) goto n6c;
        timedEventIndex = 0;
        goto c6d;
b6d:
        {
            u8 *scannedEvent = scannedCommandEntry + 0x14 + timedEventIndex * 0x34;
            if (scannedEvent[0] == 5 && *(u32 *)(scannedEvent + 0x2c) != 0 && scannedEvent[0x2a] != 0) {
                EfxAudio_ReleaseArchive(scannedEvent + 0x2c, scannedEvent + 0x12, 1);
            }
        }
        timedEventIndex++;
c6d:
        if (timedEventIndex < scannedCommandEntry[0x10]) goto b6d;
n6c:
        commandEntryIndex++;
c6c:
        if (commandEntryIndex < commandResource[3]) goto b6c;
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
        EfxSequence_ReleaseCommandsExceptEntry(gEfxCurrentSequenceContext, (u32)gEfxCurrentCommandContext);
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
        EfxCommon_StartSequence(EfxCommon_CreateInstance(gEfxCurrentInstance->primaryBattleSlot, (u32)gEfxCurrentInstance + 0x10, gEfxCurrentInstance->attachmentCount, event->f4), event->f8);
        break;
    case 22:
        if (Efx_GetSceneRuntimeState() == 1) Efx_SetSceneRuntimeState(2);
        if (gEfxSceneActorAlphaTransitionPhaseStorage[0] == 0 && (s8)gEfxSceneActorAlphaTransitionPhaseStorage[0x34] == 1) gEfxSceneActorAlphaTransitionPhaseStorage[0] = 2;
        break;
    case 21:
        if (Efx_GetSceneRuntimeState() == 1) Efx_SetSceneRuntimeState(2);
        if (event->f4 == 0) {
            u8 *g = Battle_GetContext();
            Nd *nd = *(Nd **)(g + 0xc358);
            goto c21a;
b21a:
            {
                u32 m;
                UnitActor_SetColor(nd, 0x7fff);
                UnitActor_SetAlpha(nd, 0x1f);
                m = UnitActor_GetPaletteData(g + 0x1b8 + 0x9c00, nd, &restorePaletteSource);
                TransferQueue_Push(1, UnitActor_GetPaletteAddress(nd), restorePaletteSource, m);
                UnitActor_SetPaletteUpdatesEnabled(nd, 1);
                nd = nd->next;
            }
c21a:
            if (nd != 0) goto b21a;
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
            u8 *g;
            if (gEfxScenePaletteTransitionControlStorage.paletteTransitionActive) break;
            g = Battle_GetContext();
            paletteActor = *(Nd **)(g + 0xc358);
            paletteActorIndex = 0;
            goto c21b;
b21b:
            {
                u16 c = UnitActor_GetColor(paletteActor);
                s32 cr = c & 0x1f;
                s32 cg = ((c & 0x3e0) >> 5) & 0xff;
                s32 cb = ((c & 0x7c00) >> 10) & 0xff;
                s32 ca = paletteActor->alpha;
                gEfxFirstActorRedTransitionValue[paletteActorIndex][0] = cr << 12;
                gEfxFirstActorGreenTransitionValue[paletteActorIndex][0] = cg << 12;
                gEfxFirstActorBlueTransitionValue[paletteActorIndex][0] = cb << 12;
                gEfxFirstActorAlphaTransitionValue[paletteActorIndex][0] = ca << 12;
                gEfxFirstActorRedTransitionStep[paletteActorIndex][0] = ((0x1f - cr) << 12) / event->f4;
                gEfxFirstActorGreenTransitionStep[paletteActorIndex][0] = ((0x1f - cg) << 12) / event->f4;
                gEfxFirstActorBlueTransitionStep[paletteActorIndex][0] = ((0x1f - cb) << 12) / event->f4;
                gEfxFirstActorAlphaTransitionStep[paletteActorIndex][0] = ((0x1fU - ca) << 12) / event->f4;
                UnitActor_SetPaletteUpdatesEnabled(paletteActor, 0);
                *(u32 *)(gEfxFirstActorPaletteTransitionByteCount + paletteActorIndex * 0x14) = UnitActor_GetPaletteData(g + 0x1b8 + 0x9c00, paletteActor, &sourcePaletteColors);
                *(void **)(gEfxFirstActorPaletteTransitionSteps + paletteActorIndex * 0x14) = Mem_AllocByCategory((*(u32 *)(gEfxFirstActorPaletteTransitionByteCount + paletteActorIndex * 0x14) * 0xc) >> 1, 2);
                *(void **)(gEfxFirstActorPaletteTransitionValues + paletteActorIndex * 0x14) = Mem_AllocByCategory((*(u32 *)(gEfxFirstActorPaletteTransitionByteCount + paletteActorIndex * 0x14) * 0xc) >> 1, 2);
                *(void **)(gEfxFirstActorPaletteTransitionBuffer + paletteActorIndex * 0x14) = Mem_AllocByCategory(*(u32 *)(gEfxFirstActorPaletteTransitionByteCount + paletteActorIndex * 0x14), 2);
                gEfxFirstActorPaletteTransitionState[paletteActorIndex * 0x14] = 0;
                TransferQueue_Push(0x24, *(u32 *)(gEfxFirstActorPaletteTransitionBuffer + paletteActorIndex * 0x14), PaletteHeap_GetMappedAddress(UnitActor_GetPaletteAddress(paletteActor)), *(u32 *)(gEfxFirstActorPaletteTransitionByteCount + paletteActorIndex * 0x14));
                cursor = 0;
                goto c21c;
b21c:
                {
                    u16 h = sourcePaletteColors[cursor];
                    u8 hr = h & 0x1f;
                    u8 hg = (h & 0x3e0) >> 5;
                    u8 hb = (h & 0x7c00) >> 10;
                    ((EfxPaletteRgbComponentsFx12 *)*(u8 **)(gEfxFirstActorPaletteTransitionValues + (u32)paletteActorIndex * 0x14))[cursor].redFx12 = hr << 12;
                    ((EfxPaletteRgbComponentsFx12 *)*(u8 **)(gEfxFirstActorPaletteTransitionValues + (u32)paletteActorIndex * 0x14))[cursor].greenFx12 = hg << 12;
                    ((EfxPaletteRgbComponentsFx12 *)*(u8 **)(gEfxFirstActorPaletteTransitionValues + (u32)paletteActorIndex * 0x14))[cursor].blueFx12 = hb << 12;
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
                u16 c = Map_GetLayerColor(0);
                u8 cr = c & 0x1f;
                u8 cg = (c & 0x3e0) >> 5;
                u8 cb = (c & 0x7c00) >> 10;
                gEfxScenePaletteTransitionControlStorage.layer0RedValueFx12 = cr << 12;
                gEfxScenePaletteTransitionControlStorage.layer0GreenValueFx12 = cg << 12;
                gEfxScenePaletteTransitionControlStorage.layer0BlueValueFx12 = cb << 12;
                gEfxScenePaletteTransitionControlStorage.layer0RedStepFx12 = ((0x1f - cr) << 12) / event->f4;
                gEfxScenePaletteTransitionControlStorage.layer0GreenStepFx12 = ((0x1f - cg) << 12) / event->f4;
                gEfxScenePaletteTransitionControlStorage.layer0BlueStepFx12 = ((0x1f - cb) << 12) / event->f4;
            }
            {
                u16 c = Map_GetLayerColor(2);
                u8 cr = c & 0x1f;
                u8 cg = (c & 0x3e0) >> 5;
                u8 cb = (c & 0x7c00) >> 10;
                gEfxScenePaletteTransitionControlStorage.layer2RedValueFx12 = cr << 12;
                gEfxScenePaletteTransitionControlStorage.layer2GreenValueFx12 = cg << 12;
                gEfxScenePaletteTransitionControlStorage.layer2BlueValueFx12 = cb << 12;
                gEfxScenePaletteTransitionControlStorage.layer2RedStepFx12 = ((0x1f - cr) << 12) / event->f4;
                gEfxScenePaletteTransitionControlStorage.layer2GreenStepFx12 = ((0x1f - cg) << 12) / event->f4;
                gEfxScenePaletteTransitionControlStorage.layer2BlueStepFx12 = ((0x1f - cb) << 12) / event->f4;
            }
            {
                u16 c = Map_GetLayerColor(1);
                u8 cr = c & 0x1f;
                u8 cg = (c & 0x3e0) >> 5;
                u8 cb = (c & 0x7c00) >> 10;
                u8 ca = Map_GetEnvironmentLayerAlpha(1);
                gEfxScenePaletteTransitionControlStorage.layer1RedValueFx12 = cr << 12;
                gEfxScenePaletteTransitionControlStorage.layer1GreenValueFx12 = cg << 12;
                gEfxScenePaletteTransitionControlStorage.layer1BlueValueFx12 = cb << 12;
                gEfxScenePaletteTransitionControlStorage.layer1AlphaValueFx12 = ca << 12;
                gEfxScenePaletteTransitionControlStorage.layer1RedStepFx12 = ((0x1f - cr) << 12) / event->f4;
                gEfxScenePaletteTransitionControlStorage.layer1GreenStepFx12 = ((0x1f - cg) << 12) / event->f4;
                gEfxScenePaletteTransitionControlStorage.layer1BlueStepFx12 = ((0x1f - cb) << 12) / event->f4;
                gEfxScenePaletteTransitionControlStorage.layer1AlphaStepFx12 = ((0x1fU - ca) << 12) / event->f4;
            }
            Map_SetLayerColorIntensity(0, 0x1f);
            Map_SetLayerColorMode(0, 0);
            Map_SetLayerColorIntensity(2, 0x1f);
            Map_SetLayerColorMode(2, 0);
            Map_SetLayerColorIntensity(1, 0x1f);
            Map_SetLayerColorMode(1, 0);
            gEfxScenePaletteTransitionControlStorage.paletteTransitionActive = 1;
            gEfxScenePaletteTransitionControlStorage.actorPaletteTransfersEnabled = 1;
            gEfxScenePaletteTransitionControlStorage.remainingTransitionAmount = event->f4;
        }
        break;
    case 0x29:
        EfxSequence_RequestReleaseOtherCommands(gEfxCurrentSequenceContext, (u32)gEfxCurrentCommandContext, event->f4);
        break;
    case 0x2b: {
        u8 *g = Battle_GetContext();
        s32 cameraMoveStepCount = event->f4;
        if (cameraMoveStepCount == 0) cameraMoveStepCount = 1;
        switch (*(u8 *)&event->f8) {
        case 1: {
            u8 *h = UnitActor_FindByUnit(g + 0x1b8 + 0x9c00, Unit_GetByBattleSlot(Efx_GetAttachmentBattleSlot(gEfxCurrentCommandContext->attachmentIndex)));
            if (h == 0) break;
            UnitActor_GetEffectiveTilePosition(h, (u8 *)&tileX, (u8 *)&tileY);
            Map_ProjectTileSurfacePosition(&cameraFocusX, &cameraFocusY, &projectedDepth, (u8)tileX, (u8)tileY);
            goto show;
        }
        case 2: {
            u8 *h = UnitActor_FindByUnit(g + 0x1b8 + 0x9c00, Unit_GetByBattleSlot(Efx_GetIndexedAttachmentBattleSlot(gEfxCurrentCommandContext->attachmentIndex)));
            if (h == 0) break;
            UnitActor_GetEffectiveTilePosition(h, (u8 *)&tileX, (u8 *)&tileY);
            Map_ProjectTileSurfacePosition(&cameraFocusX, &cameraFocusY, &projectedDepth, (u8)tileX, (u8)tileY);
            goto show;
        }
        case 4: {
            u8 cnt = 0;
            s32 minx;
            s32 maxx;
            s32 miny;
            s32 maxy;
            s32 maxz;
            cursor = 0;
            goto c2b;
b2b:
            {
                s32 hh = Unit_GetByBattleSlot(Efx_GetIndexedAttachmentBattleSlot(cursor));
                u8 *h;
                if (hh == 0) goto n2b;
                h = UnitActor_FindByUnit(g + 0x1b8 + 0x9c00, hh);
                if (h == 0) goto n2b;
                UnitActor_GetEffectiveTilePosition(h, (u8 *)&tileX, (u8 *)&tileY);
                Map_ProjectTileSurfacePosition(&cameraFocusX, &cameraFocusY, &projectedDepth, (u8)tileX, (u8)tileY);
                if (cnt++ == 0) {
                    maxx = cameraFocusX;
                    maxy = cameraFocusY;
                    maxz = projectedDepth;
                    minx = maxx;
                    miny = maxy;
                } else {
                    if (cameraFocusX < minx) minx = cameraFocusX;
                    else if (cameraFocusX > maxx) maxx = cameraFocusX;
                    if (cameraFocusY < miny) miny = cameraFocusY;
                    else if (cameraFocusY > maxy) maxy = cameraFocusY;
                    if (projectedDepth > maxz) maxz = projectedDepth;
                }
            }
n2b:
            cursor++;
c2b:
            if ((s32)cursor < gEfxCurrentInstance->attachmentCount) goto b2b;
            cameraFocusX = minx + (maxx - minx) / 2;
            cameraFocusY = miny + (maxy - miny) / 2;
            projectedDepth = maxz;
            goto show;
        }
        case 5:
            tileX = gEfxCurrentInstance->cameraFocusTileX;
            tileY = gEfxCurrentInstance->cameraFocusTileY;
            if (tileX == 0xff) MapCursor_GetTilePosition(&tileX, &cursorTileHeight, &tileY);
            Map_ProjectTileSurfacePosition(&cameraFocusX, &cameraFocusY, &projectedDepth, (u8)tileX, (u8)tileY);
            goto show;
        case 6:
            UnitActor_GetEffectAttachmentPosition(Unit_GetByBattleSlot(Efx_GetAttachmentBattleSlot(gEfxCurrentCommandContext->attachmentIndex)), (s16 *)&attachmentPosition);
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
        EfxTimedEventSequenceTimingView *sequenceTiming = (EfxTimedEventSequenceTimingView *)gEfxCurrentSequenceContext;
        s32 attachmentIntervalTicks = sequenceTiming->attachmentIntervalTicks;
        u32 lastAttachmentTickOffset = (gEfxCurrentInstance->attachmentCount - 1) * (u32)attachmentIntervalTicks;
        s32 firstAttachmentTriggerTick = sequenceTiming->sequenceResource->firstAttachmentTriggerTick;
        u32 lastAttachmentTriggerTick = firstAttachmentTriggerTick + lastAttachmentTickOffset;
        if (firstAttachmentTriggerTick > 0 && attachmentIntervalTicks > 0) {
            if (lastAttachmentTriggerTick <= event->f4) {
                sequenceTiming->sequenceResource->firstAttachmentTriggerTick = event->f4 - lastAttachmentTickOffset;
                sequenceTiming = (EfxTimedEventSequenceTimingView *)gEfxCurrentSequenceContext;
                sequenceTiming->sequenceResource->attachmentIntervalEndTick = (u32)sequenceTiming->sequenceResource->firstAttachmentTriggerTick + (u32)sequenceTiming->attachmentIntervalTicks;
            }
        }
        break;
    }
    case 28:
        Graphics_FadeToWhite(3, (u16)event->f4);
        break;
    case 29:
        Graphics_FadeToBlack(3, (u16)event->f4);
        break;
    }
next:
    eventIndex++;
cond:
    if (eventIndex < commandEntry[0x10]) goto body;
end:
    return 1;
}
