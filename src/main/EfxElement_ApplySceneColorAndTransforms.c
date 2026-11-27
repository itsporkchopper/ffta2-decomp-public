#include "types.h"
#pragma opt_lifetimes off
#pragma opt_propagation off
typedef struct { u32 v[4]; } EfxSceneVectorSampleCarrier;
typedef struct {
    u32 b0 : 5;
    u32 negateSceneOffsetX : 1;
    u32 negateSceneOffsetY : 1;
} EfxSceneOffsetMirrorFlagsView;
typedef struct {
    u8 p0[0x228];
    EfxSceneOffsetMirrorFlagsView sceneOffsetMirrorFlags;
} EfxSceneOffsetInstanceView;
typedef struct {
    u8 p0[0xfc];
    u8 affectedColorLayerMask;
    u8 sceneColorMode;
    u8 fe;
    u8 sceneColorUpdatesDisabled : 1;
    u8 sceneTransformUpdatesDisabled : 1;
    u8 p100[0];
} EfxSceneColorTransformResourcePrefixView;
typedef struct {
    u8 p0[0x10];
    EfxSceneColorTransformResourcePrefixView *elementResource;
    u8 p14[0x14];
    u32 evaluationIndex;
    u8 p2c[0x1cc];
    u8 sceneColorChannels[4];
    EfxSceneVectorSampleCarrier sceneOffsetSampleCarrier;
    EfxSceneVectorSampleCarrier sceneRollSampleCarrier;
} EfxSceneColorTransformElementView;
extern s32 gEfxElementSceneOffsetAndCaptureControl;
extern EfxSceneOffsetInstanceView *gEfxCurrentInstance;
extern u32 Curve_EvaluateColorChannels(void *colorCurveGroup, u32 evaluationIndex);
extern void Curve_EvaluateVector(EfxSceneVectorSampleCarrier *sampleOut, void *vectorCurveGroup, u32 evaluationIndex);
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
extern void Scene3D_SetProjectionRoll(s32 rollAngle);

#define fxm(a, b) ((s32)(((s64)(s32)(a) * (b) + 0x800) >> 12))

void EfxElement_ApplySceneColorAndTransforms(EfxSceneColorTransformElementView *element)
{
    EfxSceneColorTransformResourcePrefixView *elementResource;
    EfxSceneVectorSampleCarrier sceneOffsetSample;
    EfxSceneVectorSampleCarrier sceneRollSample;
    volatile u32 volatileColorSample;
    u32 packedColorSample;
    u32 t;
    u32 colorRgb15;

    elementResource = element->elementResource;
    if (elementResource->sceneColorUpdatesDisabled == 0) {
        packedColorSample = Curve_EvaluateColorChannels((u8 *)elementResource + 0x50, element->evaluationIndex);
        *(u32 *)element->sceneColorChannels = packedColorSample;
        volatileColorSample = packedColorSample;
        element->sceneColorChannels[0] <<= 1;
        if (element->sceneColorChannels[0] > 0x1f) {
            element->sceneColorChannels[0] = 0x1f;
        }
        element->sceneColorChannels[1] <<= 1;
        if (element->sceneColorChannels[1] > 0x1f) {
            element->sceneColorChannels[1] = 0x1f;
        }
        element->sceneColorChannels[2] <<= 1;
        if (element->sceneColorChannels[2] > 0x1f) {
            element->sceneColorChannels[2] = 0x1f;
        }
        colorRgb15 = (u16)(element->sceneColorChannels[0] | (element->sceneColorChannels[1] << 5) | (element->sceneColorChannels[2] << 10));
        element->sceneColorChannels[3] <<= 1;
        if (element->sceneColorChannels[3] == 0) {
            element->sceneColorChannels[3] = 1;
        } else if (element->sceneColorChannels[3] > 0x1f) {
            element->sceneColorChannels[3] = 0x1f;
        }
        if (elementResource->sceneColorMode == 0) {
            if (elementResource->affectedColorLayerMask & 1) {
                Map_SetLayerColor(0, colorRgb15);
            }
            if (elementResource->affectedColorLayerMask & 2) {
                Map_SetLayerColor(2, colorRgb15);
            }
            if (elementResource->affectedColorLayerMask & 4) {
                Map_SetLayerColor(1, colorRgb15);
                if (Efx_GetSceneRuntimeState() == 0) {
                    Map_SetEnvironmentLayerAlpha(1, element->sceneColorChannels[3]);
                }
            }
        } else if (elementResource->sceneColorMode == 1) {
            Graphics_SetToonTableEntry(0x1f, colorRgb15);
            if (elementResource->affectedColorLayerMask & 1) {
                Map_SetLayerColorMode(0, 2);
                Map_SetLayerColorIntensity(0, 0x1f);
                Map_SetLayerColor(0, 0x1f);
            }
            if (elementResource->affectedColorLayerMask & 4) {
                Map_SetLayerColorMode(1, 2);
                Map_SetLayerColorIntensity(1, 0x1f);
                Map_SetLayerColor(1, 0x1f);
            }
        }
    }
    if (elementResource->sceneTransformUpdatesDisabled != 0) {
        return;
    }
    Curve_EvaluateVector(&sceneOffsetSample, (u8 *)elementResource + 0x94, element->evaluationIndex);
    element->sceneOffsetSampleCarrier = sceneOffsetSample;
    if (gEfxCurrentInstance != 0) {
        if (gEfxCurrentInstance->sceneOffsetMirrorFlags.negateSceneOffsetX == 1 || gEfxCurrentInstance->sceneOffsetMirrorFlags.negateSceneOffsetY == 1) {
            if (gEfxCurrentInstance->sceneOffsetMirrorFlags.negateSceneOffsetX == 1 && gEfxCurrentInstance->sceneOffsetMirrorFlags.negateSceneOffsetY == 1) {
                element->sceneOffsetSampleCarrier.v[0] *= -1;
                element->sceneOffsetSampleCarrier.v[1] *= -1;
            } else if (gEfxCurrentInstance->sceneOffsetMirrorFlags.negateSceneOffsetX == 1) {
                element->sceneOffsetSampleCarrier.v[0] *= -1;
            } else if (gEfxCurrentInstance->sceneOffsetMirrorFlags.negateSceneOffsetY == 1) {
                element->sceneOffsetSampleCarrier.v[1] *= -1;
            }
        }
    }
    Curve_EvaluateVector(&sceneRollSample, (u8 *)elementResource + 0xc8, element->evaluationIndex);
    element->sceneRollSampleCarrier = sceneRollSample;
    {
        s32 scaledSceneOffsetYFx12 = fxm(element->sceneOffsetSampleCarrier.v[1], gEfxElementSceneOffsetAndCaptureControl);
        s32 scaledSceneOffsetXFx12 = fxm(element->sceneOffsetSampleCarrier.v[0], gEfxElementSceneOffsetAndCaptureControl);
        Map_SetLayerOffsets(0, (s16)(scaledSceneOffsetXFx12 >> 12), (s16)(-scaledSceneOffsetYFx12 >> 12));
    }
    Map_SetLayerRotation(0, (u16)element->sceneRollSampleCarrier.v[2]);
    if (*((u8 *)elementResource + 0x102) != 0) {
        s32 scaledSceneOffsetYFx12 = fxm(element->sceneOffsetSampleCarrier.v[1], gEfxElementSceneOffsetAndCaptureControl);
        s32 scaledSceneOffsetXFx12 = fxm(element->sceneOffsetSampleCarrier.v[0], gEfxElementSceneOffsetAndCaptureControl);
        Map_SetLayerOffsets(1, (s16)(scaledSceneOffsetXFx12 >> 12), (s16)(-scaledSceneOffsetYFx12 >> 12));
        Map_SetLayerRotation(1, (u16)element->sceneRollSampleCarrier.v[2]);
    }
    if (*((u8 *)elementResource + 0x100) != 0) {
        s32 scaledSceneOffsetYFx12 = fxm(element->sceneOffsetSampleCarrier.v[1], gEfxElementSceneOffsetAndCaptureControl);
        s32 scaledSceneOffsetXFx12 = fxm(element->sceneOffsetSampleCarrier.v[0], gEfxElementSceneOffsetAndCaptureControl);
        Battle_SetDrawViewOffset((s16)(scaledSceneOffsetXFx12 >> 12), (s16)(-scaledSceneOffsetYFx12 >> 12));
        Battle_SetDrawViewRoll((u16)element->sceneRollSampleCarrier.v[2]);
    }
    if (*((u8 *)elementResource + 0x101) == 0) {
        return;
    }
    {
        s32 scaledSceneOffsetYFx12 = fxm(element->sceneOffsetSampleCarrier.v[1], gEfxElementSceneOffsetAndCaptureControl);
        s32 scaledSceneOffsetXFx12 = fxm(element->sceneOffsetSampleCarrier.v[0], gEfxElementSceneOffsetAndCaptureControl);
        Scene3D_SetProjectionOffsets(scaledSceneOffsetXFx12 >> 12, -scaledSceneOffsetYFx12 >> 12);
    }
    Scene3D_SetProjectionRoll((u16)element->sceneRollSampleCarrier.v[2]);
}
