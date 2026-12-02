#include "efx_scene_transitions.h"
#include "battle_context.h"
#include "unit_actor.h"

typedef struct {
    s32 sceneOffsetScale;
    s32 sceneActorCaptureEnabled;
} EfxSceneOffsetControl;

extern EfxSceneOffsetControl gEfxElementSceneOffsetAndCaptureControl;
extern void *gEfxCurrentInstance;

#include "efx_node.h"
void EfxElement_ApplySceneColorAndTransforms(EfxSceneColorElement *element);


#pragma push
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
    u32 pad[0x39];
    u32 primaryAttachmentSlotCode;
    u8 pe8[0x100];
    s32 sharedAttachmentSlotCount;
} EfxSceneColorAttachmentContextView;
extern u32 gEfxSceneActorAlphaExclusionsAndValueStorage[];
extern EfxSceneColorAttachmentContextView gEfxContextInstanceByte3Copy;
extern u32 gEfxFirstExternalInputValue[];
extern s32 EfxElement_InitializeCommonState(EfxElement *element, EfxNode *node, s32 emissionInputFx12);
extern void MI_CpuFill8(void *destination, s32 fillByte, u32 byteCount);
extern u16 Map_GetLayerColor(s32 layerIndex);
extern u8 Map_GetLayerColorIntensity(s32 layerIndex);
extern u8 Map_GetEnvironmentLayerAlpha(s32 layerIndex);
extern u32 Util_ZeroToOne(u32 a);
extern u32 Unit_GetByBattleSlot(u32 battleSlot);
extern BattleContext *Battle_GetContext(void);

#pragma opt_lifetimes off
#pragma opt_strength_reduction off
s32 EfxElement_InitializeSceneColorAndTransforms(EfxSceneColorElement *element, EfxNode *nodeContext, s32 emissionInputFx12)
{
    EfxSceneColorElementResource *elementResource;
    u8 exclusionWriteIndex;
    EfxSceneColorAttachmentInstanceView *currentInstance;
    UnitActor *actorCursor;
    u32 t;
    u32 nextExclusionIndex;
    if (EfxElement_InitializeCommonState(&element->base, nodeContext, emissionInputFx12) == 0) {
        return 0;
    }
    elementResource = (EfxSceneColorElementResource *)element->base.elementResource;
    MI_CpuFill8(&element->savedLayer0Color, 0, 12);
    if (elementResource->restoreLayerColors != 0) {
        element->savedLayer0Color = Map_GetLayerColor(0);
        element->savedLayer0Intensity = Map_GetLayerColorIntensity(0);
        element->savedLayer2Color = Map_GetLayerColor(2);
        element->savedLayer2Intensity = Map_GetLayerColorIntensity(2);
        element->savedLayer1Color = Map_GetLayerColor(1);
        element->savedLayer1Alpha = Map_GetEnvironmentLayerAlpha(1);
        element->savedLayer1Intensity = Map_GetLayerColorIntensity(1);
    }
    EfxElement_ApplySceneColorAndTransforms(element);
    if (elementResource->colorUpdatesDisabled != 0) goto ret;
    if (gEfxElementSceneOffsetAndCaptureControl.sceneActorCaptureEnabled == 0) goto ret;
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
        gEfxSceneActorAlphaTransitionPhaseStorage.excludedUnits[0] = Unit_GetByBattleSlot(t);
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
    actorCursor = Battle_GetContext()->actorManager.activeActorHead;
    goto c3;
b3:
    if (actorCursor->alphaFactor <= 1) {
        if ((actorCursor->flags & 0x40) == 0) {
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
#pragma pop

extern s32 EfxElement_UpdateCommonState(EfxElement *element, EfxNode *node, s32 evaluationIncrementFx12);

s32 EfxElement_UpdateSceneColorAndTransforms(EfxSceneColorElement *element, EfxNode *nodeContext, s32 evaluationIncrementFx12)
{
    s32 integrationCount = EfxElement_UpdateCommonState(&element->base, nodeContext, evaluationIncrementFx12);
    if (integrationCount == 0) {
        return integrationCount;
    }
    EfxElement_ApplySceneColorAndTransforms(element);
    return integrationCount;
}

#pragma push
#pragma opt_lifetimes off
#pragma opt_propagation off
typedef struct {
    u32 b0 : 5;
    u32 negateSceneOffsetX : 1;
    u32 negateSceneOffsetY : 1;
} EfxSceneOffsetMirrorFlagsView;
typedef struct {
    u8 p0[0x228];
    EfxSceneOffsetMirrorFlagsView sceneOffsetMirrorFlags;
} EfxSceneOffsetInstanceView;
extern u32 Curve_EvaluateColorChannels(void *colorCurveGroup, u32 evaluationIndex);
extern void Graphics_SetToonTableEntry(s32 entryIndex, s32 colorRgb15);
extern void Map_SetLayerColor(s32 layerIndex, s32 colorRgb15);
extern void Map_SetLayerColorMode(s32 layerIndex, s32 colorMode);
extern void Map_SetLayerColorIntensity(s32 layerIndex, s32 colorIntensity);
extern s32 Efx_GetSceneRuntimeState(void);
extern void Map_SetEnvironmentLayerAlpha(s32 layerIndex, s32 alpha);
extern void Map_SetLayerOffsets(s32 layerIndex, s32 offsetX, s32 offsetY);
extern void Map_SetLayerRotation(s32 layerIndex, s32 rollAngle);
extern void Battle_SetDrawViewOffset(s32 offsetX, s32 offsetY);
extern void Battle_SetDrawViewRoll(s32 rollAngle);
extern void Scene3D_SetProjectionOffsets(s32 offsetX, s32 offsetY);
extern void Scene3D_SetProjectionRoll(u16 rollAngle);

#define fxm(a, b) ((s32)(((s64)(s32)(a) * (b) + 0x800) >> 12))

void EfxElement_ApplySceneColorAndTransforms(EfxSceneColorElement *element)
{
    EfxSceneColorElementResource *elementResource;
    EfxElementVec4 sceneOffsetSample;
    EfxElementVec4 sceneRollSample;
    volatile u32 volatileColorSample;
    u32 packedColorSample;
    u32 t;
    u32 colorRgb15;

    elementResource = (EfxSceneColorElementResource *)element->base.elementResource;
    if (elementResource->colorUpdatesDisabled == 0) {
        packedColorSample = Curve_EvaluateColorChannels(&elementResource->color, element->base.evaluationIndex);
        element->color.rgba = packedColorSample;
        volatileColorSample = packedColorSample;
        element->color.channels[0] <<= 1;
        if (element->color.channels[0] > 0x1f) {
            element->color.channels[0] = 0x1f;
        }
        element->color.channels[1] <<= 1;
        if (element->color.channels[1] > 0x1f) {
            element->color.channels[1] = 0x1f;
        }
        element->color.channels[2] <<= 1;
        if (element->color.channels[2] > 0x1f) {
            element->color.channels[2] = 0x1f;
        }
        colorRgb15 = (u16)(element->color.channels[0] | (element->color.channels[1] << 5) | (element->color.channels[2] << 10));
        element->color.channels[3] <<= 1;
        if (element->color.channels[3] == 0) {
            element->color.channels[3] = 1;
        } else if (element->color.channels[3] > 0x1f) {
            element->color.channels[3] = 0x1f;
        }
        if (elementResource->colorMode == 0) {
            if (elementResource->colorLayerMask & 1) {
                Map_SetLayerColor(0, colorRgb15);
            }
            if (elementResource->colorLayerMask & 2) {
                Map_SetLayerColor(2, colorRgb15);
            }
            if (elementResource->colorLayerMask & 4) {
                Map_SetLayerColor(1, colorRgb15);
                if (Efx_GetSceneRuntimeState() == 0) {
                    Map_SetEnvironmentLayerAlpha(1, element->color.channels[3]);
                }
            }
        } else if (elementResource->colorMode == 1) {
            Graphics_SetToonTableEntry(0x1f, colorRgb15);
            if (elementResource->colorLayerMask & 1) {
                Map_SetLayerColorMode(0, 2);
                Map_SetLayerColorIntensity(0, 0x1f);
                Map_SetLayerColor(0, 0x1f);
            }
            if (elementResource->colorLayerMask & 4) {
                Map_SetLayerColorMode(1, 2);
                Map_SetLayerColorIntensity(1, 0x1f);
                Map_SetLayerColor(1, 0x1f);
            }
        }
    }
    if (elementResource->transformUpdatesDisabled != 0) {
        return;
    }
    sceneOffsetSample = Curve_EvaluateVector(&elementResource->sceneOffset, element->base.evaluationIndex);
    element->sceneOffset = sceneOffsetSample;
    if (gEfxCurrentInstance != 0) {
        if (((EfxSceneOffsetInstanceView *)gEfxCurrentInstance)->sceneOffsetMirrorFlags.negateSceneOffsetX == 1 || ((EfxSceneOffsetInstanceView *)gEfxCurrentInstance)->sceneOffsetMirrorFlags.negateSceneOffsetY == 1) {
            if (((EfxSceneOffsetInstanceView *)gEfxCurrentInstance)->sceneOffsetMirrorFlags.negateSceneOffsetX == 1 && ((EfxSceneOffsetInstanceView *)gEfxCurrentInstance)->sceneOffsetMirrorFlags.negateSceneOffsetY == 1) {
                element->sceneOffset.x *= -1;
                element->sceneOffset.y *= -1;
            } else if (((EfxSceneOffsetInstanceView *)gEfxCurrentInstance)->sceneOffsetMirrorFlags.negateSceneOffsetX == 1) {
                element->sceneOffset.x *= -1;
            } else if (((EfxSceneOffsetInstanceView *)gEfxCurrentInstance)->sceneOffsetMirrorFlags.negateSceneOffsetY == 1) {
                element->sceneOffset.y *= -1;
            }
        }
    }
    sceneRollSample = Curve_EvaluateVector(&elementResource->sceneRoll, element->base.evaluationIndex);
    element->sceneRoll = sceneRollSample;
    {
        s32 scaledSceneOffsetYFx12 = fxm(element->sceneOffset.y, gEfxElementSceneOffsetAndCaptureControl.sceneOffsetScale);
        s32 scaledSceneOffsetXFx12 = fxm(element->sceneOffset.x, gEfxElementSceneOffsetAndCaptureControl.sceneOffsetScale);
        Map_SetLayerOffsets(0, (s16)(scaledSceneOffsetXFx12 >> 12), (s16)(-scaledSceneOffsetYFx12 >> 12));
    }
    Map_SetLayerRotation(0, (u16)element->sceneRoll.z);
    if (elementResource->applyLayer1Transform != 0) {
        s32 scaledSceneOffsetYFx12 = fxm(element->sceneOffset.y, gEfxElementSceneOffsetAndCaptureControl.sceneOffsetScale);
        s32 scaledSceneOffsetXFx12 = fxm(element->sceneOffset.x, gEfxElementSceneOffsetAndCaptureControl.sceneOffsetScale);
        Map_SetLayerOffsets(1, (s16)(scaledSceneOffsetXFx12 >> 12), (s16)(-scaledSceneOffsetYFx12 >> 12));
        Map_SetLayerRotation(1, (u16)element->sceneRoll.z);
    }
    if (elementResource->applyBattleViewTransform != 0) {
        s32 scaledSceneOffsetYFx12 = fxm(element->sceneOffset.y, gEfxElementSceneOffsetAndCaptureControl.sceneOffsetScale);
        s32 scaledSceneOffsetXFx12 = fxm(element->sceneOffset.x, gEfxElementSceneOffsetAndCaptureControl.sceneOffsetScale);
        Battle_SetDrawViewOffset((s16)(scaledSceneOffsetXFx12 >> 12), (s16)(-scaledSceneOffsetYFx12 >> 12));
        Battle_SetDrawViewRoll((u16)element->sceneRoll.z);
    }
    if (elementResource->applyProjectionTransform == 0) {
        return;
    }
    {
        s32 scaledSceneOffsetYFx12 = fxm(element->sceneOffset.y, gEfxElementSceneOffsetAndCaptureControl.sceneOffsetScale);
        s32 scaledSceneOffsetXFx12 = fxm(element->sceneOffset.x, gEfxElementSceneOffsetAndCaptureControl.sceneOffsetScale);
        Scene3D_SetProjectionOffsets(scaledSceneOffsetXFx12 >> 12, -scaledSceneOffsetYFx12 >> 12);
    }
    Scene3D_SetProjectionRoll((u16)element->sceneRoll.z);
}
#pragma pop

void EfxElement_NoopSceneColorDraw(void)
{
}

void EfxElement_RestoreSceneColorAndTransforms(EfxSceneColorElement *element)
{
    EfxSceneColorElementResource *elementResource = (EfxSceneColorElementResource *)element->base.elementResource;
    if (elementResource->colorUpdatesDisabled == 0 && elementResource->restoreLayerColors != 0) {
        if (elementResource->colorLayerMask & 1) {
            Map_SetLayerColor(0, 0x7fff);
            Map_SetLayerColorIntensity(0, 0x1f);
            Map_SetLayerColorMode(0, 0);
        }
        if (elementResource->colorLayerMask & 2) {
            Map_SetLayerColor(2, 0x7fff);
            Map_SetLayerColorIntensity(2, 0x1f);
            Map_SetLayerColorMode(2, 0);
        }
        if (elementResource->colorLayerMask & 4) {
            Map_SetLayerColor(1, element->savedLayer1Color);
            if (Efx_GetSceneRuntimeState() == 0) {
                Map_SetEnvironmentLayerAlpha(1, element->savedLayer1Alpha);
            }
            Map_SetLayerColorIntensity(1, element->savedLayer1Intensity);
            Map_SetLayerColorMode(1, 0);
        }
    }
    if (elementResource->transformUpdatesDisabled == 0) {
        Map_SetLayerOffsets(0, 0, 0);
        Map_SetLayerRotation(0, 0);
        Map_SetLayerOffsets(1, 0, 0);
        Map_SetLayerRotation(1, 0);
        Battle_SetDrawViewOffset(0, 0);
        Battle_SetDrawViewRoll(0);
        Scene3D_SetProjectionOffsets(0, 0);
        Scene3D_SetProjectionRoll(0);
    }
}

void EfxElement_SetSceneOffsetScale(s32 offsetScaleFx12)
{
    gEfxElementSceneOffsetAndCaptureControl.sceneOffsetScale = offsetScaleFx12;
}

void EfxElement_SetSceneActorCaptureEnabled(s32 sceneActorCaptureEnabled)
{
    gEfxElementSceneOffsetAndCaptureControl.sceneActorCaptureEnabled = sceneActorCaptureEnabled;
}

EfxSceneOffsetControl gEfxElementSceneOffsetAndCaptureControl = { 0x1000, 0x1 };
