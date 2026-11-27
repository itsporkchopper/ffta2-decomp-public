#include "types.h"
#pragma opt_propagation off
typedef struct { u32 w[4]; } EfxSpriteDrawVectorWords;
typedef struct { s32 drawControlCode, f4, drawControlValueLowWord, drawControlValueHighWord; } EfxSpriteDrawControlWordsView;
typedef struct { u8 pad[0x214]; s32 drawTransformMatrixAddress, spriteAlphaMultiplierAddress; } EfxSpriteInstanceDrawPointerView;
extern EfxSpriteDrawControlWordsView gEfxDrawControlCode;
extern EfxSpriteInstanceDrawPointerView *gEfxCurrentInstance;
extern void EfxElement_ReleaseThunk(void *element, void *node);
extern u16 FX_Atan2Idx(s32 y, s32 x);
extern void EfxElement_InitColorModulation(void *element, void *a, void *rgbaModulationOut);
extern void Color_MultiplyRgbaBytes(void *rgbaOut, void *leftRgba, void *rightRgba);
extern s32 Curve_EvaluateLinearIntegerChannel(void *channel, s32 evaluationIndex);
extern s32 Efx_DrawSpriteResourceFrame(void *spriteResource, void *renderParameters, s32 frameIndexMode);
extern u8 *Efx_GetSpriteSequenceEntryForPlaybackState(void *sequenceResource, void *playbackState);

typedef struct {
    u8 pad0[0x12c];
    u16 pa : 2; u16 releaseWhenFrameUnavailable : 1; u16 wrapFrameIndex : 1; u16 pb : 1; u16 alignRotationToPositionDelta : 1; u16 pc : 5; u16 advanceFrameWithEvaluationIndex : 1; u16 pd : 1; u16 f13 : 1;
} EfxSpriteResourceFlagView;

typedef struct {
    u8 pad0[0x48];
    u8 rotationOrder;
    u8 pe : 5; u8 drawControlCode : 3;
    u8 pf : 2; u8 f4ag : 3; u8 pg : 3;
    u8 pad4b[0x12c - 0x4b];
    u16 flags;
    u8 pad12e[2];
    u8 spriteResourceKey, spriteSequenceResourceKey;
    u8 pad132[2];
    void *spriteResource;
    void *spriteSequenceResource;
    u8 pad13c[0x170 - 0x13c];
    u8 f170;
} EfxSpriteResourceParametersView;

typedef struct {
    u8 pad0[0x10];
    EfxSpriteDrawVectorWords scaleWords;
    EfxSpriteDrawVectorWords rotationWords;
    s32 frameOffsetX, frameOffsetY;
    u8 *transformMatrix;
    u8 spriteColor[4];
    u16 frameIndex;
    u8 rotationOrder;
    u8 pad43;
    s32 drawSortDepthBias;
    u16 useCameraAxes : 1; u16 drawControlCode : 3; u16 flipX : 1; u16 flipY : 1; u16 useFixedDepth : 1; u16 reverseTextureU : 1; u16 b8 : 1;
    u16 pad4a;
    s32 drawTransformMatrixAddress, spriteAlphaMultiplierAddress;
} EfxSpriteFrameDrawParameters;

typedef struct {
    u8 colorModulation[4];
    EfxSpriteFrameDrawParameters drawParameters;
} EfxSpriteDrawWorkspace;

typedef struct {
    u8 elementKind;
    u8 pad1[0xf];
    EfxSpriteResourceParametersView *resourceParameters;
    u8 pad14[0x28 - 0x14];
    s32 evaluationIndex;
    u8 pad2c[0x90 - 0x2c];
    s32 positionDeltaX, positionDeltaY, positionDeltaZ;
    u8 pad9c[0xf8 - 0x9c];
    s32 rotationZIndex;
    u8 pad0fc[0x24c - 0xfc];
    s32 drawSortDepthBias;
    u8 pad250x[0x256 - 0x250];
    u8 flipX, flipY, frameIndexOffset;
} EfxSpriteElementDrawView;

void EfxElement_DrawSpriteResource(EfxSpriteElementDrawView *element, void *node)
{
    EfxSpriteDrawWorkspace drawWorkspace;
    EfxSpriteResourceParametersView *resourceParameters;
    s32 projectedDeltaMagnitude, y, c;
    s32 projectedPositionDelta;
    if (element->elementKind == 0) return;
    resourceParameters = element->resourceParameters;
    if (resourceParameters->spriteResourceKey == 0) return;
    if ((((EfxSpriteResourceFlagView *)resourceParameters)->alignRotationToPositionDelta)) {
        s32 scaledDeltaY, scaledDeltaZ;
        scaledDeltaZ = (s32)(((s64)element->positionDeltaZ * 0x800 + 0x800) >> 12);
        scaledDeltaY = (s32)(((s64)element->positionDeltaY * 0xddb + 0x800) >> 12);
        projectedPositionDelta = scaledDeltaY - scaledDeltaZ;
        if (projectedPositionDelta < 0) projectedDeltaMagnitude = -projectedPositionDelta; else projectedDeltaMagnitude = projectedPositionDelta;
        c = element->positionDeltaX;
        if (c < 0) projectedDeltaMagnitude -= c; else projectedDeltaMagnitude += c;
        if (projectedDeltaMagnitude < 5) {
            *(s32 *)((u8 *)element + 0xf8) = *(s32 *)((u8 *)element + 0x250);
        } else {
            y = FX_Atan2Idx(c, projectedPositionDelta);
            y = -y; y += (s32)0xffffc001;
            *(s32 *)((u8 *)element + 0xf8) = y;
            *(s32 *)((u8 *)element + 0x250) = y;
        }
    }
    EfxElement_InitColorModulation(element, (u8 *)element + 0x238, drawWorkspace.colorModulation);
    Color_MultiplyRgbaBytes(drawWorkspace.drawParameters.spriteColor, (u8 *)element + 0x248, drawWorkspace.colorModulation);
    if (drawWorkspace.colorModulation[3] == 0) return;
    drawWorkspace.drawParameters.transformMatrix = (u8 *)element + 0x1f8;
    drawWorkspace.drawParameters.drawControlCode = resourceParameters->drawControlCode;
    drawWorkspace.drawParameters.rotationWords = *(EfxSpriteDrawVectorWords *)((u8 *)element + 0xf0);
    drawWorkspace.drawParameters.scaleWords = *(EfxSpriteDrawVectorWords *)((u8 *)element + 0x100);
    drawWorkspace.drawParameters.useCameraAxes = resourceParameters->f4ag;
    drawWorkspace.drawParameters.flipX = element->flipX;
    drawWorkspace.drawParameters.flipY = element->flipY;
    drawWorkspace.drawParameters.rotationOrder = resourceParameters->rotationOrder;
    c = Curve_EvaluateLinearIntegerChannel((u8 *)resourceParameters + 0x30, element->evaluationIndex);
    y = c >> 31;
    gEfxDrawControlCode.drawControlCode = resourceParameters->drawControlCode;
    gEfxDrawControlCode.drawControlValueLowWord = c;
    gEfxDrawControlCode.drawControlValueHighWord = y;
    if (resourceParameters->spriteSequenceResourceKey == 0) {
        if (((EfxSpriteResourceFlagView *)resourceParameters)->advanceFrameWithEvaluationIndex) {
            drawWorkspace.drawParameters.frameIndex = (u32)element->evaluationIndex >> 1;
        } else {
            drawWorkspace.drawParameters.frameIndex = 0;
        }
        if (element->frameIndexOffset != 0xff) {
            drawWorkspace.drawParameters.frameIndex = drawWorkspace.drawParameters.frameIndex + element->frameIndexOffset;
        }
        drawWorkspace.drawParameters.frameOffsetX = 0;
        drawWorkspace.drawParameters.frameOffsetY = 0;
        drawWorkspace.drawParameters.drawSortDepthBias = element->drawSortDepthBias;
        drawWorkspace.drawParameters.useFixedDepth = resourceParameters->f170 & 1;
        drawWorkspace.drawParameters.reverseTextureU = ((u8 *)element)[0x25d] & 1;
        drawWorkspace.drawParameters.b8 = (u8)((EfxSpriteResourceFlagView *)resourceParameters)->f13 & 1;
        drawWorkspace.drawParameters.drawTransformMatrixAddress = gEfxCurrentInstance->drawTransformMatrixAddress;
        drawWorkspace.drawParameters.spriteAlphaMultiplierAddress = gEfxCurrentInstance->spriteAlphaMultiplierAddress;
        c = Efx_DrawSpriteResourceFrame(resourceParameters->spriteResource, &drawWorkspace.drawParameters, ((EfxSpriteResourceFlagView *)resourceParameters)->wrapFrameIndex);
        if (((EfxSpriteResourceFlagView *)resourceParameters)->wrapFrameIndex) return;
        if (!((EfxSpriteResourceFlagView *)resourceParameters)->releaseWhenFrameUnavailable) return;
        if (c != 0) return;
        EfxElement_ReleaseThunk(element, node);
    } else {
        u8 *sequenceEntry = Efx_GetSpriteSequenceEntryForPlaybackState(resourceParameters->spriteSequenceResource, (u8 *)element + 0x259);
        if (sequenceEntry == 0) {
            EfxElement_ReleaseThunk(element, node);
            return;
        }
        drawWorkspace.drawParameters.frameIndex = *(s16 *)(sequenceEntry + 0xa);
        drawWorkspace.drawParameters.frameOffsetX = *(s32 *)sequenceEntry;
        drawWorkspace.drawParameters.frameOffsetY = *(s32 *)(sequenceEntry + 4);
        drawWorkspace.drawParameters.drawSortDepthBias = element->drawSortDepthBias;
        drawWorkspace.drawParameters.useFixedDepth = resourceParameters->f170 & 1;
        drawWorkspace.drawParameters.reverseTextureU = ((u8 *)element)[0x25d] & 1;
        drawWorkspace.drawParameters.b8 = (u8)((EfxSpriteResourceFlagView *)resourceParameters)->f13 & 1;
        drawWorkspace.drawParameters.drawTransformMatrixAddress = gEfxCurrentInstance->drawTransformMatrixAddress;
        drawWorkspace.drawParameters.spriteAlphaMultiplierAddress = gEfxCurrentInstance->spriteAlphaMultiplierAddress;
        Efx_DrawSpriteResourceFrame(resourceParameters->spriteResource, &drawWorkspace.drawParameters, 0);
    }
}
