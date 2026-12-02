#include "types.h"
#pragma opt_propagation off
#include "efx_node.h"
typedef struct { s32 drawControlCode, f4, drawControlValueLowWord, drawControlValueHighWord; } EfxSpriteDrawControlWordsView;
typedef struct { u8 pad[0x214]; s32 drawTransformMatrixAddress, spriteAlphaMultiplierAddress; } EfxSpriteInstanceDrawPointerView;
extern EfxSpriteDrawControlWordsView gEfxDrawControlCode;
extern EfxSpriteInstanceDrawPointerView *gEfxCurrentInstance;
extern void EfxElement_ReleaseThunk(EfxElement *element, EfxNode *node);
extern u16 FX_Atan2Idx(s32 y, s32 x);
extern void EfxElement_InitColorModulation(EfxElement *element, void *unused, void *rgbaModulationOut);
extern void Color_MultiplyRgbaBytes(void *rgbaOut, void *leftRgba, void *rightRgba);
extern s32 Curve_EvaluateLinearIntegerChannel(void *channel, s32 evaluationIndex);
extern s32 Efx_DrawSpriteResourceFrame(void *spriteResource, void *renderParameters, s32 frameIndexMode);
extern u8 *Efx_GetSpriteSequenceEntryForPlaybackState(void *sequenceResource, EfxSpritePlaybackState *playbackState);

typedef struct {
    u8 pad0[0x10];
    EfxElementVec4 scaleWords;
    EfxElementVec4 rotationWords;
    s32 frameOffsetX, frameOffsetY;
    EfxElementMatrix *transformMatrix;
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

void EfxElement_DrawSpriteResource(EfxSpriteElement *element, EfxNode *node)
{
    EfxSpriteDrawWorkspace drawWorkspace;
    EfxSpriteElementResource *resourceParameters;
    s32 projectedDeltaMagnitude, y, c;
    s32 projectedPositionDelta;
    if (element->base.kind == 0) return;
    resourceParameters = (EfxSpriteElementResource *)element->base.elementResource;
    if (resourceParameters->spriteNumber == 0) return;
    if (resourceParameters->alignRotationToMotion) {
        s32 scaledDeltaY, scaledDeltaZ;
        scaledDeltaZ = (s32)(((s64)element->base.positionDelta.z * 0x800 + 0x800) >> 12);
        scaledDeltaY = (s32)(((s64)element->base.positionDelta.y * 0xddb + 0x800) >> 12);
        projectedPositionDelta = scaledDeltaY - scaledDeltaZ;
        if (projectedPositionDelta < 0) projectedDeltaMagnitude = -projectedPositionDelta; else projectedDeltaMagnitude = projectedPositionDelta;
        c = element->base.positionDelta.x;
        if (c < 0) projectedDeltaMagnitude -= c; else projectedDeltaMagnitude += c;
        if (projectedDeltaMagnitude < 5) {
            element->base.rotation.z = element->cachedRotationZ;
        } else {
            y = FX_Atan2Idx(c, projectedPositionDelta);
            y = -y; y += (s32)0xffffc001;
            element->base.rotation.z = y;
            element->cachedRotationZ = y;
        }
    }
    EfxElement_InitColorModulation(&element->base, &element->drawPosition, drawWorkspace.colorModulation);
    Color_MultiplyRgbaBytes(drawWorkspace.drawParameters.spriteColor, &element->color, drawWorkspace.colorModulation);
    if (drawWorkspace.colorModulation[3] == 0) return;
    drawWorkspace.drawParameters.transformMatrix = &element->drawMatrix;
    drawWorkspace.drawParameters.drawControlCode = resourceParameters->base.drawControlCode;
    drawWorkspace.drawParameters.rotationWords = element->base.rotation;
    drawWorkspace.drawParameters.scaleWords = element->base.scale;
    drawWorkspace.drawParameters.useCameraAxes = resourceParameters->base.transformMode;
    drawWorkspace.drawParameters.flipX = element->flipX;
    drawWorkspace.drawParameters.flipY = element->flipY;
    drawWorkspace.drawParameters.rotationOrder = resourceParameters->base.rotationOrder;
    c = Curve_EvaluateLinearIntegerChannel(&resourceParameters->base.drawControlValue, element->base.evaluationIndex);
    y = c >> 31;
    gEfxDrawControlCode.drawControlCode = resourceParameters->base.drawControlCode;
    gEfxDrawControlCode.drawControlValueLowWord = c;
    gEfxDrawControlCode.drawControlValueHighWord = y;
    if (resourceParameters->spriteSequenceNumber == 0) {
        if (resourceParameters->frameFromTick) {
            drawWorkspace.drawParameters.frameIndex = (u32)element->base.evaluationIndex >> 1;
        } else {
            drawWorkspace.drawParameters.frameIndex = 0;
        }
        if (element->frameIndexOffset != 0xff) {
            drawWorkspace.drawParameters.frameIndex = drawWorkspace.drawParameters.frameIndex + element->frameIndexOffset;
        }
        drawWorkspace.drawParameters.frameOffsetX = 0;
        drawWorkspace.drawParameters.frameOffsetY = 0;
        drawWorkspace.drawParameters.drawSortDepthBias = element->drawSortDepthBias;
        drawWorkspace.drawParameters.useFixedDepth = resourceParameters->fixedDepthFlags & 1;
        drawWorkspace.drawParameters.reverseTextureU = element->textureXFlipEnabled & 1;
        drawWorkspace.drawParameters.b8 = (u8)resourceParameters->unk_12c_13 & 1;
        drawWorkspace.drawParameters.drawTransformMatrixAddress = gEfxCurrentInstance->drawTransformMatrixAddress;
        drawWorkspace.drawParameters.spriteAlphaMultiplierAddress = gEfxCurrentInstance->spriteAlphaMultiplierAddress;
        c = Efx_DrawSpriteResourceFrame(resourceParameters->spriteResource, &drawWorkspace.drawParameters, resourceParameters->loopPlayback);
        if (resourceParameters->loopPlayback) return;
        if (!resourceParameters->releaseWhenFrameUnavailable) return;
        if (c != 0) return;
        EfxElement_ReleaseThunk(&element->base, node);
    } else {
        u8 *sequenceEntry = Efx_GetSpriteSequenceEntryForPlaybackState(resourceParameters->spriteSequenceResource, &element->playback);
        if (sequenceEntry == 0) {
            EfxElement_ReleaseThunk(&element->base, node);
            return;
        }
        drawWorkspace.drawParameters.frameIndex = *(s16 *)(sequenceEntry + 0xa);
        drawWorkspace.drawParameters.frameOffsetX = *(s32 *)sequenceEntry;
        drawWorkspace.drawParameters.frameOffsetY = *(s32 *)(sequenceEntry + 4);
        drawWorkspace.drawParameters.drawSortDepthBias = element->drawSortDepthBias;
        drawWorkspace.drawParameters.useFixedDepth = resourceParameters->fixedDepthFlags & 1;
        drawWorkspace.drawParameters.reverseTextureU = element->textureXFlipEnabled & 1;
        drawWorkspace.drawParameters.b8 = (u8)resourceParameters->unk_12c_13 & 1;
        drawWorkspace.drawParameters.drawTransformMatrixAddress = gEfxCurrentInstance->drawTransformMatrixAddress;
        drawWorkspace.drawParameters.spriteAlphaMultiplierAddress = gEfxCurrentInstance->spriteAlphaMultiplierAddress;
        Efx_DrawSpriteResourceFrame(resourceParameters->spriteResource, &drawWorkspace.drawParameters, 0);
    }
}
