#pragma opt_loop_invariants off
#pragma opt_lifetimes off
#pragma opt_rotateloops off
#pragma opt_optimizecontrolflow off
#include "types.h"

typedef struct M { s32 m[12]; } M;
typedef struct Kf {
    u32 c : 5;
    u32 b : 4;
    u32 a : 5;
    u32 pad : 9;
    u32 f23 : 1;
    u32 f24 : 1;
} Kf;
typedef struct K {
    Kf f0;
    float scaleX;
    float scaleY;
    s16 translationX;
    s16 translationY;
    s16 translationZ;
    s16 h12;
    s16 h14;
    s16 h16;
    u8 pad18[4];
    float rotationDegrees;
    u32 f20;
    u16 h24;
    u16 h26;
    float keyframeTime;
    u8 pad2c[8];
    u16 h34;
    u16 pad36;
    u16 h38;
} K;
typedef struct S4 {
    u32 f0;
    float f4;
} S4;
typedef struct P0 {
    u8 b0;
    u8 pad1;
    u16 h2;
    u16 h4;
} P0;
typedef struct N {
    K *k;
    u32 pad4[2];
    u16 *paletteBuffer;
    void *f10;
    void (*cb)(M *, void *, void *);
    u8 pad18[8];
    u8 b20;
    u8 b21;
    u16 h22;
    s16 h24;
    s16 h26;
    s16 h28;
    s16 h2a;
    struct N *next;
    u8 pad30[4];
    struct N *child;
} N;
typedef struct Self {
    P0 *f0;
    S4 *f4;
} Self;
typedef struct C {
    P0 *p0;
    K *k;
    N *n;
    float t;
    u32 f10;
    s32 f14;
    u16 col;
    u16 pad;
    u32 f1c;
} C;

extern const volatile s16 gFxSinCosFirstQuadrantView[];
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
    s32 dd;
    s32 dv[5];
    s32 pA;
    s32 pv4;
    s32 pv3;
    s32 pv2;
    s32 pv1;
    s32 pv0;
    s32 effectiveAlphaFx12;
    u8 paletteEffectMode;
    s32 pang;
    u8 pB;
    s32 pC;
    u16 *sourcePalette;
    s32 translationXFx12, translationYFx12, translationZFx12, preRotationTranslationXFx12, preRotationTranslationYFx12, scaleXFx12, scaleYFx12;
    s32 cR, cG, cB, c2R, c2G, c2B;
    s32 pf4;
    s32 interpolationFactorFx12;
    K *keyframeCursor;
    K *rootKeyframe;
    float keyframeTimeDelta;
    s32 pf8;
    s32 db;
    s32 rotationDegreesFx12;
    s32 dr;
    s32 dg;
    s32 paletteEffectStrengthFx12;
    K *variantKeyframe;
    K *startKeyframe;
    float effectiveAnimationTime;
    s32 pc;
    enum { DY_MIN = (-2147483647 - 1), DY_MAX = 2147483647 } dy;
    enum { DX_MIN = (-2147483647 - 1), DX_MAX = 2147483647 } dx;
    float maximumKeyframeTime;
    s32 pR, pG, pBl;
    s32 ft;
    enum { TQ_MIN = (-2147483647 - 1), TQ_MAX = 2147483647 } tq;
    while (displayNode != 0) {
    nodeTransform = *parentTransform;
    rootKeyframe = displayNode->k;
    effectiveAnimationTime = animationTime;
    if (rootKeyframe->f0.f24) {
        S4 *s4 = displayInstance->f4;
        if (effectiveAnimationTime > s4->f4) {
            float lim = s4->f4;
            effectiveAnimationTime = (float)fmod((double)animationTime, (double)lim);
        }
    }
    if (rootKeyframe->f0.f23) {
        maximumKeyframeTime = 0;
        for (keyframeCursor = rootKeyframe; ; keyframeCursor = Graphics_GetDisplayResourceNode(displayInstance->f4, keyframeCursor->h34)) {
            if (keyframeCursor == 0) break;
            variantKeyframe = keyframeCursor;
            for (;;) {
                if (variantKeyframe == 0) {
                    if (keyframeCursor != 0) {
                        if (!(maximumKeyframeTime >= keyframeCursor->keyframeTime)) maximumKeyframeTime = keyframeCursor->keyframeTime;
                    }
                    break;
                }
                if (variantKeyframe->h16 == animationVariantId) {
                    if (!(maximumKeyframeTime >= keyframeCursor->keyframeTime)) maximumKeyframeTime = keyframeCursor->keyframeTime;
                    break;
                }
                variantKeyframe = Graphics_GetDisplayResourceNode(displayInstance->f4, variantKeyframe->h38);
            }
        }
        if (0.0f == maximumKeyframeTime) {
            effectiveAnimationTime = 0;
        } else if (effectiveAnimationTime > maximumKeyframeTime) {
            effectiveAnimationTime = (float)fmod((double)effectiveAnimationTime, (double)maximumKeyframeTime);
        }
    }
    for (keyframeCursor = displayNode->k, startKeyframe = 0; keyframeCursor != 0; keyframeCursor = Graphics_GetDisplayResourceNode(displayInstance->f4, keyframeCursor->h34)) {
    for (variantKeyframe = keyframeCursor; ; variantKeyframe = Graphics_GetDisplayResourceNode(displayInstance->f4, variantKeyframe->h38)) {
        if (variantKeyframe == 0) {
            variantKeyframe = keyframeCursor;
            break;
        }
        if (variantKeyframe->h16 == animationVariantId) break;
    }
    if (variantKeyframe->keyframeTime < effectiveAnimationTime) {
        if (keyframeCursor->h34 != 0xffff) {
            startKeyframe = variantKeyframe;
            continue;
        }
    }
    if (variantKeyframe->keyframeTime == effectiveAnimationTime || startKeyframe == 0) startKeyframe = variantKeyframe;
    rotationDegreesFx12 = FX(startKeyframe->rotationDegrees);
    translationXFx12 = startKeyframe->translationX << 12;
    translationYFx12 = startKeyframe->translationY << 12;
    translationZFx12 = startKeyframe->translationZ << 12;
    preRotationTranslationXFx12 = startKeyframe->h12 << 12;
    preRotationTranslationYFx12 = startKeyframe->h14 << 12;
    scaleXFx12 = FX(startKeyframe->scaleX);
    scaleYFx12 = FX(startKeyframe->scaleY);
    cR = (startKeyframe->h24 & 0x1f) << 12;
    cG = ((startKeyframe->h24 >> 5) & 0x1f) << 12;
    cB = ((startKeyframe->h24 >> 10) & 0x1f) << 12;
    effectiveAlphaFx12 = (((s32)startKeyframe->f0.a * inheritedAlpha) / 31) << 12;
    paletteEffectMode = startKeyframe->f0.b;
    paletteEffectStrengthFx12 = startKeyframe->f0.c;
    if (paletteEffectMode == 0) paletteEffectStrengthFx12 = 0;
    paletteEffectStrengthFx12 <<= 12;
    c2R = (startKeyframe->h26 & 0x1f) << 12;
    c2G = ((startKeyframe->h26 >> 5) & 0x1f) << 12;
    c2B = ((startKeyframe->h26 >> 10) & 0x1f) << 12;
    if (variantKeyframe != startKeyframe) {
        keyframeTimeDelta = variantKeyframe->keyframeTime - startKeyframe->keyframeTime;
        if (0.0f != keyframeTimeDelta) {
            interpolationFactorFx12 = FX((effectiveAnimationTime - startKeyframe->keyframeTime) / keyframeTimeDelta);
        } else {
            interpolationFactorFx12 = 0x1000;
        }
        if (interpolationFactorFx12 > 0x1000) interpolationFactorFx12 = 0x1000;
        if (interpolationFactorFx12 < 0) interpolationFactorFx12 = 0;
        pang = FX(variantKeyframe->rotationDegrees);
        pv0 = variantKeyframe->translationX;
        pv1 = variantKeyframe->translationY;
        pv2 = variantKeyframe->translationZ;
        pv3 = variantKeyframe->h12;
        pv4 = variantKeyframe->h14;
        pf4 = FX(variantKeyframe->scaleX);
        pf8 = FX(variantKeyframe->scaleY);
        pc = variantKeyframe->h24;
        pR = (pc & 0x1f) << 12;
        pG = ((pc >> 5) & 0x1f) << 12;
        pBl = ((pc >> 10) & 0x1f) << 12;
        pA = ((s32)variantKeyframe->f0.a * inheritedAlpha) / 31;
        pB = variantKeyframe->f0.b;
        pC = variantKeyframe->f0.c;
        if (pB == 0) pC = 0;
        dx = (pv0 << 12) - translationXFx12;
        dy = (pv1 << 12) - translationYFx12;
        dv[0] = (pv2 << 12) - translationZFx12;
        dv[1] = (pv3 << 12) - preRotationTranslationXFx12;
        dv[2] = (pv4 << 12) - preRotationTranslationYFx12;
        dv[3] = pf4 - scaleXFx12;
        dv[4] = pf8 - scaleYFx12;
        dr = pR - cR;
        dg = pG - cG;
        db = pBl - cB;
        translationXFx12 += fxm(dx, interpolationFactorFx12);
        translationYFx12 += fxm(dy, interpolationFactorFx12);
        translationZFx12 += fxm(dv[0], interpolationFactorFx12);
        preRotationTranslationXFx12 += fxm(dv[1], interpolationFactorFx12);
        preRotationTranslationYFx12 += fxm(dv[2], interpolationFactorFx12);
        scaleXFx12 += fxm(dv[3], interpolationFactorFx12);
        scaleYFx12 += fxm(dv[4], interpolationFactorFx12);
        cR += fxm(dr, interpolationFactorFx12);
        cG += fxm(dg, interpolationFactorFx12);
        cB += fxm(db, interpolationFactorFx12);
        tq = fxm(((variantKeyframe->h26 & 0x1f) << 12) - c2R, interpolationFactorFx12);
        c2R += tq;
        tq = fxm((((variantKeyframe->h26 >> 5) & 0x1f) << 12) - c2G, interpolationFactorFx12);
        c2G += tq;
        c2B += fxm((((variantKeyframe->h26 >> 10) & 0x1f) << 12) - c2B, interpolationFactorFx12);
        effectiveAlphaFx12 += fxm((pA << 12) - effectiveAlphaFx12, interpolationFactorFx12);
        paletteEffectStrengthFx12 += fxm((pC << 12) - paletteEffectStrengthFx12, interpolationFactorFx12);
        dd = pang - rotationDegreesFx12;
        if (dd > 0xb4000) rotationDegreesFx12 += 0x168000;
        if (pang - rotationDegreesFx12 < -0xb4000) rotationDegreesFx12 -= 0x168000;
        rotationDegreesFx12 += fxm(pang - rotationDegreesFx12, interpolationFactorFx12);
        if (rotationDegreesFx12 < 0) rotationDegreesFx12 += 0x168000;
        if (rotationDegreesFx12 > 0x168000) rotationDegreesFx12 -= 0x168000;
        if (pB != paletteEffectMode) paletteEffectMode = 0;
    }
    preRotationTranslationXFx12 += displayNode->h24 << 12;
    preRotationTranslationYFx12 += displayNode->h26 << 12;
    translationXFx12 += displayNode->h28 << 12;
    translationYFx12 += displayNode->h2a << 12;
    MTX_Identity43_(&translationTransform);
    translationTransform.m[9] = translationXFx12 >> 12;
    translationTransform.m[10] = translationYFx12 >> 12;
    translationTransform.m[11] = translationZFx12 >> 12;
    MTX_Identity43_(&preRotationTranslationTransform);
    preRotationTranslationTransform.m[9] = preRotationTranslationXFx12 >> 12;
    preRotationTranslationTransform.m[10] = preRotationTranslationYFx12 >> 12;
    MTX_Scale43_(&scaleTransform, scaleXFx12, scaleYFx12, 0x1000);
    {
        s32 q = ((rotationDegreesFx12 >> 12) * 0xffff) / 360;
        s32 sinCosIndex = (u16)q >> 4;
        s32 c1 = gFxSinCosFirstQuadrantView[sinCosIndex * 2 + 1];
        MTX_RotZ43_(&rotationTransform, gFxSinCosFirstQuadrantView[sinCosIndex * 2], c1);
    }
    {
        s32 a = displayNode->b20 << 12;
        if ((displayNode->b21 & 1) == 0) a = 0;
        if (displayNode->b21 & 2) a >>= 1;
        effectiveAlphaFx12 = FX_Div(fxm(a, effectiveAlphaFx12), 0x1f000);
    }
    MTX_Concat43(&scaleTransform, &preRotationTranslationTransform, &nodeTransform);
    MTX_Concat43(&nodeTransform, &rotationTransform, &nodeTransform);
    MTX_Concat43(&nodeTransform, &translationTransform, &nodeTransform);
    MTX_Concat43(&nodeTransform, parentTransform, &nodeTransform);
    drawContext.p0 = Graphics_GetDisplayResourceEntry(displayInstance->f0, startKeyframe->f20 + displayNode->h22);
    drawContext.k = startKeyframe;
    drawContext.col = (cR >> 12) | ((cG >> 12) << 5) | ((cB >> 12) << 10);
    drawContext.n = displayNode;
    drawContext.f10 = drawDepthBias;
    drawContext.t = animationTime;
    drawContext.f14 = effectiveAlphaFx12 >> 12;
    drawContext.f1c = a204;
    if (displayNode->paletteBuffer != 0 && paletteEffectMode != 0 && paletteTransfersEnabled != 0 && drawContext.p0 != 0) {
        u32 paletteEntryIndex;
        s32 sourcePaletteColor;
        s32 paletteRed, G, Bb;
        sourcePalette = (u16 *)((u8 *)displayInstance->f0 + (displayInstance->f0->h4 << 4) + (drawContext.p0->h2 << 4));
        paletteEntryIndex = 0;
        goto c3;
    b3:
        sourcePaletteColor = sourcePalette[paletteEntryIndex];
        G = (sourcePaletteColor >> 5) & 0x1f;
        paletteRed = sourcePaletteColor & 0x1f;
        Bb = (sourcePaletteColor >> 10) & 0x1f;
        switch (paletteEffectMode) {
        case 1: {
            ft = FXM(c2R, paletteEffectStrengthFx12);
            ft = (ft >> 12) / 31;
            paletteRed += ft;
            ft = FXM(c2G, paletteEffectStrengthFx12);
            ft = (ft >> 12) / 31;
            G += ft;
            ft = FXM(c2B, paletteEffectStrengthFx12);
            ft = (ft >> 12) / 31;
            Bb += ft;
            break;
        }
        case 2: {
            ft = FXM(c2R, paletteEffectStrengthFx12);
            ft = (ft >> 12) / 31;
            paletteRed -= ft;
            ft = FXM(c2G, paletteEffectStrengthFx12);
            ft = (ft >> 12) / 31;
            G -= ft;
            ft = FXM(c2B, paletteEffectStrengthFx12);
            ft = (ft >> 12) / 31;
            Bb -= ft;
            break;
        }
        case 3:
            paletteRed = (paletteRed * (fxm(c2R, paletteEffectStrengthFx12) >> 12)) / 31;
            G = (G * (fxm(c2G, paletteEffectStrengthFx12) >> 12)) / 31;
            Bb = (Bb * (fxm(c2B, paletteEffectStrengthFx12) >> 12)) / 31;
            break;
        case 4: {
            s32 weightedGrayLevel = Color_GetWeightedGrayLevel((u16)((c2R >> 12) | ((c2G >> 12) << 5) | ((c2B >> 12) << 10)));
            paletteRed += (paletteEffectStrengthFx12 * ((weightedGrayLevel * (c2R >> 12)) / 31 - paletteRed)) / 31;
            G += (paletteEffectStrengthFx12 * ((weightedGrayLevel * (c2G >> 12)) / 31 - G)) / 31;
            Bb += (paletteEffectStrengthFx12 * ((weightedGrayLevel * (c2B >> 12)) / 31 - Bb)) / 31;
            break;
        }
        }
        if (paletteRed < 0) paletteRed = 0;
        if (paletteRed > 0x1f) paletteRed = 0x1f;
        if (G < 0) G = 0;
        if (G > 0x1f) G = 0x1f;
        if (Bb < 0) Bb = 0;
        if (Bb > 0x1f) Bb = 0x1f;
        displayNode->paletteBuffer[paletteEntryIndex] = paletteRed | (G << 5) | (Bb << 10);
        paletteEntryIndex = (u16)(paletteEntryIndex + 1);
    c3:
        if ((s32)paletteEntryIndex < drawContext.p0->b0) goto b3;
        if (GraphicsTransferQueue_ContainsTransfer(displayNode->paletteBuffer, displayNode->f10) == 0) {
            TransferQueue_Push(1, displayNode->f10, displayNode->paletteBuffer, drawContext.p0->b0 * 2);
        }
    }
    if (displayNode->cb != 0) displayNode->cb(&nodeTransform, displayInstance, &drawContext);
    else defaultDrawCallback(&nodeTransform, displayInstance, &drawContext);
    break;
    }
    if (displayNode->child != 0) {
        Graphics_TraverseAnimatedDisplayNodes(displayInstance, &nodeTransform, displayNode->child, animationVariantId, animationTime, (u8)(effectiveAlphaFx12 >> 12), defaultDrawCallback, a204, paletteTransfersEnabled, drawDepthBias);
    }
    displayNode = displayNode->next;
    }
}
