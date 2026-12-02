#pragma opt_loop_invariants off
#pragma opt_lifetimes off
#pragma opt_rotateloops off
#pragma opt_optimizecontrolflow off
#include "types.h"

typedef struct M { s32 m[12]; } M;
typedef struct Kf {
    u32 paletteEffectStrength : 5;
    u32 paletteEffectMode : 4;
    u32 keyframeAlpha : 5;
    u32 pad : 9;
    u32 wrapsAtLastKeyframeTime : 1;
    u32 wrapsAtResourceDuration : 1;
} Kf;
typedef struct K {
    Kf f0;
    float scaleX;
    float scaleY;
    s16 translationX;
    s16 translationY;
    s16 translationZ;
    s16 keyframePreRotationX;
    s16 keyframePreRotationY;
    s16 keyframeVariantId;
    u8 pad18[4];
    float rotationDegrees;
    u32 displayEntryIndex;
    u16 vertexColorRgb5;
    u16 paletteEffectColorRgb5;
    float keyframeTime;
    u8 pad2c[8];
    u16 nextKeyframeIndex;
    u16 pad36;
    u16 nextVariantKeyframeIndex;
} K;
typedef struct S4 {
    u32 f0;
    float resourceAnimationDuration;
} S4;
typedef struct P0 {
    u8 paletteColorCount;
    u8 pad1;
    u16 paletteOffsetBlocks16;
    u16 resourcePaletteOffsetBlocks16;
} P0;
typedef struct N {
    K *rootAnimationKeyframe;
    u32 pad4[2];
    u16 *paletteBuffer;
    void *paletteUploadDestination;
    void (*nodeDrawCallback)(M *, void *, void *);
    u8 pad18[8];
    u8 nodeAlpha;
    u8 alphaControlBits;
    u16 displayEntryIndexOffset;
    s16 additionalPreRotationX;
    s16 additionalPreRotationY;
    s16 additionalTranslationX;
    s16 additionalTranslationY;
    struct N *next;
    u8 pad30[4];
    struct N *child;
} N;
typedef struct Self {
    P0 *displayResourceBase;
    S4 *animationResourceBase;
} Self;
typedef struct C {
    P0 *displayResourceEntry;
    K *selectedDrawKeyframe;
    N *sourceDisplayNode;
    float originalAnimationTime;
    u32 nodeDrawDepthBias;
    s32 drawAlpha;
    u16 drawVertexColorRgb5;
    u16 pad;
    u32 f1c;
} C;

extern const s16 gFxSinCosTable[];
extern double fmod(double, double);
extern K *Graphics_GetDisplayResourceNode(S4 *, u32);
extern P0 *Graphics_GetDisplayResourceEntry(P0 *, u32);
extern void MTX_Identity43_(M *);
extern void MTX_Scale43_(M *, s32, s32, s32);
extern void MTX_RotZ43_(M *, s32, s32);
extern void MTX_Concat43(M *, M *, M *);
extern s32 FX_Div(s32, s32);
extern s32 Color_GetWeightedGrayLevel(u32);
extern s32 GraphicsTransferQueue_ContainsTransfer(void *, void *);
extern void TransferQueue_Push(s32, void *, void *, u32);

#define FX(e) ((s32)(((e) > 0.0f) ? (0.5f + 4096.0f * (e)) : (4096.0f * (e) - 0.5f)))

#define FXM(a, b) ((s32)(((s64)(a) * (b) + 0x800) >> 12))
static inline s32 fxm(s32 a, s32 b)
{
    return (s32)(((s64)a * b + 0x800) >> 12);
}

void Graphics_TraverseAnimatedDisplayNodes(Self *displayInstance, M *parentTransform, N *displayNode, s32 animationVariantId, float animationTime, s16 inheritedAlpha, void (*defaultDrawCallback)(M *, void *, void *), u32 a204, u32 paletteTransfersEnabled, u32 drawDepthBias)
{
    M nodeTransform;
    C drawContext;
    M translationTransform;
    M scaleTransform;
    M preRotationTranslationTransform;
    M rotationTransform;
    s32 rotationDeltaFx12;
    s32 dv[5];
    s32 nextInheritedAlpha;
    s32 nextPreRotationTranslationY;
    s32 nextPreRotationTranslationX;
    s32 nextTranslationZ;
    s32 nextTranslationY;
    s32 nextTranslationX;
    s32 effectiveAlphaFx12;
    u8 paletteEffectMode;
    s32 nextRotationDegreesFx12;
    u8 nextPaletteEffectMode;
    s32 nextPaletteEffectStrength;
    u16 *sourcePalette;
    s32 translationXFx12, translationYFx12, translationZFx12, preRotationTranslationXFx12, preRotationTranslationYFx12, scaleXFx12, scaleYFx12;
    s32 vertexRedFx12, vertexGreenFx12, vertexBlueFx12, effectRedFx12, effectGreenFx12, effectBlueFx12;
    s32 nextScaleXFx12;
    s32 interpolationFactorFx12;
    K *keyframeCursor;
    K *rootKeyframe;
    float keyframeTimeDelta;
    s32 nextScaleYFx12;
    s32 vertexBlueDeltaFx12;
    s32 rotationDegreesFx12;
    s32 vertexRedDeltaFx12;
    s32 vertexGreenDeltaFx12;
    s32 paletteEffectStrengthFx12;
    K *variantKeyframe;
    K *startKeyframe;
    float effectiveAnimationTime;
    s32 nextVertexColorRgb5;
    enum { DY_MIN = (-2147483647 - 1), DY_MAX = 2147483647 } dy;
    enum { DX_MIN = (-2147483647 - 1), DX_MAX = 2147483647 } dx;
    float maximumKeyframeTime;
    s32 nextVertexRedFx12, nextVertexGreenFx12, nextVertexBlueFx12;
    s32 ft;
    enum { TQ_MIN = (-2147483647 - 1), TQ_MAX = 2147483647 } tq;
    while (displayNode != 0) {
    nodeTransform = *parentTransform;
    rootKeyframe = displayNode->rootAnimationKeyframe;
    effectiveAnimationTime = animationTime;
    if (rootKeyframe->f0.wrapsAtResourceDuration) {
        S4 *animationResourceBase = displayInstance->animationResourceBase;
        if (effectiveAnimationTime > animationResourceBase->resourceAnimationDuration) {
            float animationDuration = animationResourceBase->resourceAnimationDuration;
            effectiveAnimationTime = (float)fmod((double)animationTime, (double)animationDuration);
        }
    }
    if (rootKeyframe->f0.wrapsAtLastKeyframeTime) {
        maximumKeyframeTime = 0;
        for (keyframeCursor = rootKeyframe; ; keyframeCursor = Graphics_GetDisplayResourceNode(displayInstance->animationResourceBase, keyframeCursor->nextKeyframeIndex)) {
            if (keyframeCursor == 0) break;
            variantKeyframe = keyframeCursor;
            for (;;) {
                if (variantKeyframe == 0) {
                    if (keyframeCursor != 0) {
                        if (!(maximumKeyframeTime >= keyframeCursor->keyframeTime)) maximumKeyframeTime = keyframeCursor->keyframeTime;
                    }
                    break;
                }
                if (variantKeyframe->keyframeVariantId == animationVariantId) {
                    if (!(maximumKeyframeTime >= keyframeCursor->keyframeTime)) maximumKeyframeTime = keyframeCursor->keyframeTime;
                    break;
                }
                variantKeyframe = Graphics_GetDisplayResourceNode(displayInstance->animationResourceBase, variantKeyframe->nextVariantKeyframeIndex);
            }
        }
        if (0.0f == maximumKeyframeTime) {
            effectiveAnimationTime = 0;
        } else if (effectiveAnimationTime > maximumKeyframeTime) {
            effectiveAnimationTime = (float)fmod((double)effectiveAnimationTime, (double)maximumKeyframeTime);
        }
    }
    for (keyframeCursor = displayNode->rootAnimationKeyframe, startKeyframe = 0; keyframeCursor != 0; keyframeCursor = Graphics_GetDisplayResourceNode(displayInstance->animationResourceBase, keyframeCursor->nextKeyframeIndex)) {
    for (variantKeyframe = keyframeCursor; ; variantKeyframe = Graphics_GetDisplayResourceNode(displayInstance->animationResourceBase, variantKeyframe->nextVariantKeyframeIndex)) {
        if (variantKeyframe == 0) {
            variantKeyframe = keyframeCursor;
            break;
        }
        if (variantKeyframe->keyframeVariantId == animationVariantId) break;
    }
    if (variantKeyframe->keyframeTime < effectiveAnimationTime) {
        if (keyframeCursor->nextKeyframeIndex != 0xffff) {
            startKeyframe = variantKeyframe;
            continue;
        }
    }
    if (variantKeyframe->keyframeTime == effectiveAnimationTime || startKeyframe == 0) startKeyframe = variantKeyframe;
    rotationDegreesFx12 = FX(startKeyframe->rotationDegrees);
    translationXFx12 = startKeyframe->translationX << 12;
    translationYFx12 = startKeyframe->translationY << 12;
    translationZFx12 = startKeyframe->translationZ << 12;
    preRotationTranslationXFx12 = startKeyframe->keyframePreRotationX << 12;
    preRotationTranslationYFx12 = startKeyframe->keyframePreRotationY << 12;
    scaleXFx12 = FX(startKeyframe->scaleX);
    scaleYFx12 = FX(startKeyframe->scaleY);
    vertexRedFx12 = (startKeyframe->vertexColorRgb5 & 0x1f) << 12;
    vertexGreenFx12 = ((startKeyframe->vertexColorRgb5 >> 5) & 0x1f) << 12;
    vertexBlueFx12 = ((startKeyframe->vertexColorRgb5 >> 10) & 0x1f) << 12;
    effectiveAlphaFx12 = (((s32)startKeyframe->f0.keyframeAlpha * inheritedAlpha) / 31) << 12;
    paletteEffectMode = startKeyframe->f0.paletteEffectMode;
    paletteEffectStrengthFx12 = startKeyframe->f0.paletteEffectStrength;
    if (paletteEffectMode == 0) paletteEffectStrengthFx12 = 0;
    paletteEffectStrengthFx12 <<= 12;
    effectRedFx12 = (startKeyframe->paletteEffectColorRgb5 & 0x1f) << 12;
    effectGreenFx12 = ((startKeyframe->paletteEffectColorRgb5 >> 5) & 0x1f) << 12;
    effectBlueFx12 = ((startKeyframe->paletteEffectColorRgb5 >> 10) & 0x1f) << 12;
    if (variantKeyframe != startKeyframe) {
        keyframeTimeDelta = variantKeyframe->keyframeTime - startKeyframe->keyframeTime;
        if (0.0f != keyframeTimeDelta) {
            interpolationFactorFx12 = FX((effectiveAnimationTime - startKeyframe->keyframeTime) / keyframeTimeDelta);
        } else {
            interpolationFactorFx12 = 0x1000;
        }
        if (interpolationFactorFx12 > 0x1000) interpolationFactorFx12 = 0x1000;
        if (interpolationFactorFx12 < 0) interpolationFactorFx12 = 0;
        nextRotationDegreesFx12 = FX(variantKeyframe->rotationDegrees);
        nextTranslationX = variantKeyframe->translationX;
        nextTranslationY = variantKeyframe->translationY;
        nextTranslationZ = variantKeyframe->translationZ;
        nextPreRotationTranslationX = variantKeyframe->keyframePreRotationX;
        nextPreRotationTranslationY = variantKeyframe->keyframePreRotationY;
        nextScaleXFx12 = FX(variantKeyframe->scaleX);
        nextScaleYFx12 = FX(variantKeyframe->scaleY);
        nextVertexColorRgb5 = variantKeyframe->vertexColorRgb5;
        nextVertexRedFx12 = (nextVertexColorRgb5 & 0x1f) << 12;
        nextVertexGreenFx12 = ((nextVertexColorRgb5 >> 5) & 0x1f) << 12;
        nextVertexBlueFx12 = ((nextVertexColorRgb5 >> 10) & 0x1f) << 12;
        nextInheritedAlpha = ((s32)variantKeyframe->f0.keyframeAlpha * inheritedAlpha) / 31;
        nextPaletteEffectMode = variantKeyframe->f0.paletteEffectMode;
        nextPaletteEffectStrength = variantKeyframe->f0.paletteEffectStrength;
        if (nextPaletteEffectMode == 0) nextPaletteEffectStrength = 0;
        dx = (nextTranslationX << 12) - translationXFx12;
        dy = (nextTranslationY << 12) - translationYFx12;
        dv[0] = (nextTranslationZ << 12) - translationZFx12;
        dv[1] = (nextPreRotationTranslationX << 12) - preRotationTranslationXFx12;
        dv[2] = (nextPreRotationTranslationY << 12) - preRotationTranslationYFx12;
        dv[3] = nextScaleXFx12 - scaleXFx12;
        dv[4] = nextScaleYFx12 - scaleYFx12;
        vertexRedDeltaFx12 = nextVertexRedFx12 - vertexRedFx12;
        vertexGreenDeltaFx12 = nextVertexGreenFx12 - vertexGreenFx12;
        vertexBlueDeltaFx12 = nextVertexBlueFx12 - vertexBlueFx12;
        translationXFx12 += fxm(dx, interpolationFactorFx12);
        translationYFx12 += fxm(dy, interpolationFactorFx12);
        translationZFx12 += fxm(dv[0], interpolationFactorFx12);
        preRotationTranslationXFx12 += fxm(dv[1], interpolationFactorFx12);
        preRotationTranslationYFx12 += fxm(dv[2], interpolationFactorFx12);
        scaleXFx12 += fxm(dv[3], interpolationFactorFx12);
        scaleYFx12 += fxm(dv[4], interpolationFactorFx12);
        vertexRedFx12 += fxm(vertexRedDeltaFx12, interpolationFactorFx12);
        vertexGreenFx12 += fxm(vertexGreenDeltaFx12, interpolationFactorFx12);
        vertexBlueFx12 += fxm(vertexBlueDeltaFx12, interpolationFactorFx12);
        tq = fxm(((variantKeyframe->paletteEffectColorRgb5 & 0x1f) << 12) - effectRedFx12, interpolationFactorFx12);
        effectRedFx12 += tq;
        tq = fxm((((variantKeyframe->paletteEffectColorRgb5 >> 5) & 0x1f) << 12) - effectGreenFx12, interpolationFactorFx12);
        effectGreenFx12 += tq;
        effectBlueFx12 += fxm((((variantKeyframe->paletteEffectColorRgb5 >> 10) & 0x1f) << 12) - effectBlueFx12, interpolationFactorFx12);
        effectiveAlphaFx12 += fxm((nextInheritedAlpha << 12) - effectiveAlphaFx12, interpolationFactorFx12);
        paletteEffectStrengthFx12 += fxm((nextPaletteEffectStrength << 12) - paletteEffectStrengthFx12, interpolationFactorFx12);
        rotationDeltaFx12 = nextRotationDegreesFx12 - rotationDegreesFx12;
        if (rotationDeltaFx12 > 0xb4000) rotationDegreesFx12 += 0x168000;
        if (nextRotationDegreesFx12 - rotationDegreesFx12 < -0xb4000) rotationDegreesFx12 -= 0x168000;
        rotationDegreesFx12 += fxm(nextRotationDegreesFx12 - rotationDegreesFx12, interpolationFactorFx12);
        if (rotationDegreesFx12 < 0) rotationDegreesFx12 += 0x168000;
        if (rotationDegreesFx12 > 0x168000) rotationDegreesFx12 -= 0x168000;
        if (nextPaletteEffectMode != paletteEffectMode) paletteEffectMode = 0;
    }
    preRotationTranslationXFx12 += displayNode->additionalPreRotationX << 12;
    preRotationTranslationYFx12 += displayNode->additionalPreRotationY << 12;
    translationXFx12 += displayNode->additionalTranslationX << 12;
    translationYFx12 += displayNode->additionalTranslationY << 12;
    MTX_Identity43_(&translationTransform);
    translationTransform.m[9] = translationXFx12 >> 12;
    translationTransform.m[10] = translationYFx12 >> 12;
    translationTransform.m[11] = translationZFx12 >> 12;
    MTX_Identity43_(&preRotationTranslationTransform);
    preRotationTranslationTransform.m[9] = preRotationTranslationXFx12 >> 12;
    preRotationTranslationTransform.m[10] = preRotationTranslationYFx12 >> 12;
    MTX_Scale43_(&scaleTransform, scaleXFx12, scaleYFx12, 0x1000);
    {
        s32 rotationAngleIndex = ((rotationDegreesFx12 >> 12) * 0xffff) / 360;
        s32 sinCosIndex = (u16)rotationAngleIndex >> 4;
        s32 rotationCosineFx12 = ((const volatile s16 *)gFxSinCosTable)[sinCosIndex * 2 + 1];
        MTX_RotZ43_(&rotationTransform, ((const volatile s16 *)gFxSinCosTable)[sinCosIndex * 2], rotationCosineFx12);
    }
    {
        s32 nodeAlphaFx12 = displayNode->nodeAlpha << 12;
        if ((displayNode->alphaControlBits & 1) == 0) nodeAlphaFx12 = 0;
        if (displayNode->alphaControlBits & 2) nodeAlphaFx12 >>= 1;
        effectiveAlphaFx12 = FX_Div(fxm(nodeAlphaFx12, effectiveAlphaFx12), 0x1f000);
    }
    MTX_Concat43(&scaleTransform, &preRotationTranslationTransform, &nodeTransform);
    MTX_Concat43(&nodeTransform, &rotationTransform, &nodeTransform);
    MTX_Concat43(&nodeTransform, &translationTransform, &nodeTransform);
    MTX_Concat43(&nodeTransform, parentTransform, &nodeTransform);
    drawContext.displayResourceEntry = Graphics_GetDisplayResourceEntry(displayInstance->displayResourceBase, startKeyframe->displayEntryIndex + displayNode->displayEntryIndexOffset);
    drawContext.selectedDrawKeyframe = startKeyframe;
    drawContext.drawVertexColorRgb5 = (vertexRedFx12 >> 12) | ((vertexGreenFx12 >> 12) << 5) | ((vertexBlueFx12 >> 12) << 10);
    drawContext.sourceDisplayNode = displayNode;
    drawContext.nodeDrawDepthBias = drawDepthBias;
    drawContext.originalAnimationTime = animationTime;
    drawContext.drawAlpha = effectiveAlphaFx12 >> 12;
    drawContext.f1c = a204;
    if (displayNode->paletteBuffer != 0 && paletteEffectMode != 0 && paletteTransfersEnabled != 0 && drawContext.displayResourceEntry != 0) {
        u32 paletteEntryIndex;
        s32 sourcePaletteColor;
        s32 paletteRed, paletteGreen, paletteBlue;
        sourcePalette = (u16 *)((u8 *)displayInstance->displayResourceBase + (displayInstance->displayResourceBase->resourcePaletteOffsetBlocks16 << 4) + (drawContext.displayResourceEntry->paletteOffsetBlocks16 << 4));
        paletteEntryIndex = 0;
        goto c3;
    b3:
        sourcePaletteColor = sourcePalette[paletteEntryIndex];
        paletteGreen = (sourcePaletteColor >> 5) & 0x1f;
        paletteRed = sourcePaletteColor & 0x1f;
        paletteBlue = (sourcePaletteColor >> 10) & 0x1f;
        switch (paletteEffectMode) {
        case 1: {
            ft = FXM(effectRedFx12, paletteEffectStrengthFx12);
            ft = (ft >> 12) / 31;
            paletteRed += ft;
            ft = FXM(effectGreenFx12, paletteEffectStrengthFx12);
            ft = (ft >> 12) / 31;
            paletteGreen += ft;
            ft = FXM(effectBlueFx12, paletteEffectStrengthFx12);
            ft = (ft >> 12) / 31;
            paletteBlue += ft;
            break;
        }
        case 2: {
            ft = FXM(effectRedFx12, paletteEffectStrengthFx12);
            ft = (ft >> 12) / 31;
            paletteRed -= ft;
            ft = FXM(effectGreenFx12, paletteEffectStrengthFx12);
            ft = (ft >> 12) / 31;
            paletteGreen -= ft;
            ft = FXM(effectBlueFx12, paletteEffectStrengthFx12);
            ft = (ft >> 12) / 31;
            paletteBlue -= ft;
            break;
        }
        case 3:
            paletteRed = (paletteRed * (fxm(effectRedFx12, paletteEffectStrengthFx12) >> 12)) / 31;
            paletteGreen = (paletteGreen * (fxm(effectGreenFx12, paletteEffectStrengthFx12) >> 12)) / 31;
            paletteBlue = (paletteBlue * (fxm(effectBlueFx12, paletteEffectStrengthFx12) >> 12)) / 31;
            break;
        case 4: {
            s32 weightedGrayLevel = Color_GetWeightedGrayLevel((u16)((effectRedFx12 >> 12) | ((effectGreenFx12 >> 12) << 5) | ((effectBlueFx12 >> 12) << 10)));
            paletteRed += (paletteEffectStrengthFx12 * ((weightedGrayLevel * (effectRedFx12 >> 12)) / 31 - paletteRed)) / 31;
            paletteGreen += (paletteEffectStrengthFx12 * ((weightedGrayLevel * (effectGreenFx12 >> 12)) / 31 - paletteGreen)) / 31;
            paletteBlue += (paletteEffectStrengthFx12 * ((weightedGrayLevel * (effectBlueFx12 >> 12)) / 31 - paletteBlue)) / 31;
            break;
        }
        }
        if (paletteRed < 0) paletteRed = 0;
        if (paletteRed > 0x1f) paletteRed = 0x1f;
        if (paletteGreen < 0) paletteGreen = 0;
        if (paletteGreen > 0x1f) paletteGreen = 0x1f;
        if (paletteBlue < 0) paletteBlue = 0;
        if (paletteBlue > 0x1f) paletteBlue = 0x1f;
        displayNode->paletteBuffer[paletteEntryIndex] = paletteRed | (paletteGreen << 5) | (paletteBlue << 10);
        paletteEntryIndex = (u16)(paletteEntryIndex + 1);
    c3:
        if ((s32)paletteEntryIndex < drawContext.displayResourceEntry->paletteColorCount) goto b3;
        if (GraphicsTransferQueue_ContainsTransfer(displayNode->paletteBuffer, displayNode->paletteUploadDestination) == 0) {
            TransferQueue_Push(1, displayNode->paletteUploadDestination, displayNode->paletteBuffer, drawContext.displayResourceEntry->paletteColorCount * 2);
        }
    }
    if (displayNode->nodeDrawCallback != 0) displayNode->nodeDrawCallback(&nodeTransform, displayInstance, &drawContext);
    else defaultDrawCallback(&nodeTransform, displayInstance, &drawContext);
    break;
    }
    if (displayNode->child != 0) {
        Graphics_TraverseAnimatedDisplayNodes(displayInstance, &nodeTransform, displayNode->child, animationVariantId, animationTime, (u8)(effectiveAlphaFx12 >> 12), defaultDrawCallback, a204, paletteTransfersEnabled, drawDepthBias);
    }
    displayNode = displayNode->next;
    }
}
