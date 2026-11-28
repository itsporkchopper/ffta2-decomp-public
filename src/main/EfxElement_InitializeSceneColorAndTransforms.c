#include "types.h"
typedef struct EfxSceneColorActorLinkView {
    struct EfxSceneColorActorLinkView *next;
    u32 f4;
    u32 f8;
    u32 unit;
    u8 p10[0xca];
    u16 hda;
    u8 pdc[0x13];
    u8 alphaFactor;
} EfxSceneColorActorLinkView;
typedef struct {
    u8 p0[0x8];
    u8 primaryAttachmentSlotCode;
    u8 p9[7];
    u8 f10[0x1db];
    u8 f1eb[4];
    u8 attachmentScanCount;
    u8 p1f0[2];
    struct { u16 lo : 9; u16 useSharedAttachmentSlots : 1; } h1f2;
    u8 p1f4[0x34];
    struct { u32 collectAttachmentAlphaExclusions : 1; } attachmentAlphaExclusionControl;
} EfxSceneColorAttachmentInstanceView;
typedef struct {
    u8 actorAlphaTransitionPhase;
    u8 p1[3];
    u32 firstExcludedUnit;
    u8 p8[0x2c];
    s8 sceneActorAlphaFactor;
} EfxSceneActorAlphaTransitionView;
typedef struct {
    u8 p0[0xfc];
    u8 affectedColorLayerMask;
    u8 sceneColorMode;
    u8 layerColorRestoreEnabled;
    u8 sceneColorUpdatesDisabled : 1;
} EfxSceneColorResourceControlView;
typedef struct {
    u8 p0[0x10];
    EfxSceneColorResourceControlView *elementResource;
    u8 p14[0x208];
    u16 savedLayer0Color;
    u8 p21e;
    u8 savedLayer0ColorIntensity;
    u16 savedLayer2Color;
    u8 p222;
    u8 savedLayer2ColorIntensity;
    u16 savedLayer1Color;
    u8 savedLayer1Alpha;
    u8 savedLayer1ColorIntensity;
} EfxSceneColorSnapshotElementView;
typedef struct {
    u32 pad[0x39];
    u32 primaryAttachmentSlotCode;
    u8 pe8[0x100];
    s32 sharedAttachmentSlotCount;
} EfxSceneColorAttachmentContextView;
extern u32 gEfxElementSceneOffsetAndCaptureControl[];
extern EfxSceneActorAlphaTransitionView gEfxSceneActorAlphaTransitionPhaseStorage;
extern u32 gEfxSceneActorAlphaExclusionsAndValueStorage[];
extern EfxSceneColorAttachmentInstanceView *gEfxCurrentInstance;
extern EfxSceneColorAttachmentContextView gEfxContextInstanceByte3Copy;
extern u32 gEfxFirstExternalInputValue[];
extern s32 EfxElement_InitializeCommonState(void *element);
extern void MI_CpuFill8(void *destination, s32 fillByte, u32 byteCount);
extern u16 Map_GetLayerColor(s32 layerIndex);
extern u8 Map_GetLayerColorIntensity(s32 layerIndex);
extern u8 Map_GetEnvironmentLayerAlpha(s32 layerIndex);
extern void EfxElement_ApplySceneColorAndTransforms(void *element);
extern u32 Util_ZeroToOne(u32 a);
extern u32 Unit_GetByBattleSlot(u32 battleSlot);
extern u8 *Battle_GetContext(void);

#pragma opt_lifetimes off
#pragma opt_strength_reduction off
BOOL EfxElement_InitializeSceneColorAndTransforms(EfxSceneColorSnapshotElementView *element)
{
    EfxSceneColorResourceControlView *elementResource;
    u8 exclusionWriteIndex;
    EfxSceneColorAttachmentInstanceView *currentInstance;
    EfxSceneColorActorLinkView *actorCursor;
    u32 t;
    u32 nextExclusionIndex;
    if (EfxElement_InitializeCommonState(element) == 0) {
        return 0;
    }
    elementResource = element->elementResource;
    MI_CpuFill8(&element->savedLayer0Color, 0, 12);
    if (elementResource->layerColorRestoreEnabled != 0) {
        element->savedLayer0Color = Map_GetLayerColor(0);
        element->savedLayer0ColorIntensity = Map_GetLayerColorIntensity(0);
        element->savedLayer2Color = Map_GetLayerColor(2);
        element->savedLayer2ColorIntensity = Map_GetLayerColorIntensity(2);
        element->savedLayer1Color = Map_GetLayerColor(1);
        element->savedLayer1Alpha = Map_GetEnvironmentLayerAlpha(1);
        element->savedLayer1ColorIntensity = Map_GetLayerColorIntensity(1);
    }
    EfxElement_ApplySceneColorAndTransforms(element);
    if (elementResource->sceneColorUpdatesDisabled != 0) goto ret;
    if (gEfxElementSceneOffsetAndCaptureControl[1] == 0) goto ret;
    if (gEfxSceneActorAlphaTransitionPhaseStorage.actorAlphaTransitionPhase != 0) goto ret;
    if (gEfxSceneActorAlphaTransitionPhaseStorage.sceneActorAlphaFactor != 0x1f) goto ret;
    exclusionWriteIndex = 0;
    MI_CpuFill8(&gEfxSceneActorAlphaTransitionPhaseStorage, exclusionWriteIndex, 0x38);
    gEfxSceneActorAlphaTransitionPhaseStorage.actorAlphaTransitionPhase = 1;
    gEfxSceneActorAlphaTransitionPhaseStorage.sceneActorAlphaFactor = 0x1f;
    currentInstance = gEfxCurrentInstance;
    if (currentInstance->attachmentAlphaExclusionControl.collectAttachmentAlphaExclusions) {
        if (currentInstance->h1f2.useSharedAttachmentSlots == 0) {
            t = Util_ZeroToOne(currentInstance->primaryAttachmentSlotCode);
        } else {
            t = Util_ZeroToOne(gEfxContextInstanceByte3Copy.primaryAttachmentSlotCode);
        }
        gEfxSceneActorAlphaTransitionPhaseStorage.firstExcludedUnit = Unit_GetByBattleSlot(t);
        currentInstance = gEfxCurrentInstance;
        exclusionWriteIndex = 0;
        if (currentInstance->h1f2.useSharedAttachmentSlots == 0) {
            goto c1;
        b1:
            t = Unit_GetByBattleSlot(Util_ZeroToOne(currentInstance->f10[exclusionWriteIndex]));
            nextExclusionIndex = exclusionWriteIndex + 1;
            gEfxSceneActorAlphaExclusionsAndValueStorage[nextExclusionIndex] = t;
            exclusionWriteIndex = nextExclusionIndex;
        c1:
            currentInstance = gEfxCurrentInstance;
            if (exclusionWriteIndex < currentInstance->attachmentScanCount) goto b1;
        } else {
            goto c2;
        b2:
            t = Unit_GetByBattleSlot(Util_ZeroToOne(gEfxFirstExternalInputValue[exclusionWriteIndex]));
            nextExclusionIndex = exclusionWriteIndex + 1;
            gEfxSceneActorAlphaExclusionsAndValueStorage[nextExclusionIndex] = t;
            exclusionWriteIndex = nextExclusionIndex;
        c2:
            if (exclusionWriteIndex < gEfxContextInstanceByte3Copy.sharedAttachmentSlotCount) goto b2;
        }
    }
    actorCursor = *(EfxSceneColorActorLinkView **)(Battle_GetContext() + 0xc358);
    goto c3;
b3:
    if (actorCursor->alphaFactor <= 1) {
        if ((actorCursor->hda & 0x40) == 0) {
            t = actorCursor->unit;
            nextExclusionIndex = exclusionWriteIndex + 1;
            gEfxSceneActorAlphaExclusionsAndValueStorage[exclusionWriteIndex++] = t;
        }
    }
    actorCursor = actorCursor->next;
c3:
    if (actorCursor != 0) goto b3;
ret:
    return 1;
}
