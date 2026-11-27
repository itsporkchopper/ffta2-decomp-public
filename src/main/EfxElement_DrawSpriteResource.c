#include "types.h"
#pragma opt_propagation off
typedef struct { u32 w[4]; } V16;
typedef struct { s32 f0, f4, f8, fc; } G;
typedef struct { u8 pad[0x214]; s32 f214, f218; } D;
extern G gEfxDrawControlCode;
extern D *gEfxCurrentInstance;
extern void EfxElement_ReleaseThunk(void *o, void *x);
extern u16 FX_Atan2Idx(s32 a, s32 b);
extern void EfxElement_InitColorModulation(void *o, void *a, void *b);
extern void Color_MultiplyRgbaBytes(void *a, void *b, void *c);
extern s32 Curve_EvaluateLinearIntegerChannel(void *a, s32 b);
extern s32 Efx_DrawSpriteResourceFrame(void *a, void *b, s32 c);
extern u8 *Efx_GetSpriteSequenceEntryForPlaybackState(void *a, void *b);

typedef struct {
    u8 pad0[0x12c];
    u16 pa : 2; u16 releaseWhenFrameUnavailable : 1; u16 wrapFrameIndex : 1; u16 pb : 1; u16 alignRotationToPositionDelta : 1; u16 pc : 5; u16 advanceFrameWithEvaluationIndex : 1; u16 pd : 1; u16 f13 : 1;
} EfxSpriteResourceFlagView;

typedef struct {
    u8 pad0[0x48];
    u8 f48;
    u8 pe : 5; u8 f49a : 3;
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
    V16 v10;
    V16 v20;
    s32 frameOffsetX, frameOffsetY;
    u8 *transformMatrix;
    u8 spriteColor[4];
    u16 frameIndex;
    u8 f42;
    u8 pad43;
    s32 f44;
    u16 useCameraAxes : 1; u16 a : 3; u16 flipX : 1; u16 flipY : 1; u16 useFixedDepth : 1; u16 reverseTextureU : 1; u16 b8 : 1;
    u16 pad4a;
    s32 f4c, f50;
} EfxSpriteFrameDrawParameters;

typedef struct {
    u8 colorModulation[4];
    EfxSpriteFrameDrawParameters drawParameters;
} EfxSpriteDrawWorkspace;

typedef struct {
    u8 b0;
    u8 pad1[0xf];
    EfxSpriteResourceParametersView *resourceParameters;
    u8 pad14[0x28 - 0x14];
    s32 evaluationIndex;
    u8 pad2c[0x90 - 0x2c];
    s32 positionDeltaX, positionDeltaY, positionDeltaZ;
    u8 pad9c[0xf8 - 0x9c];
    s32 rotationZIndex;
    u8 pad0fc[0x24c - 0xfc];
    s32 f24c;
    u8 pad250x[0x256 - 0x250];
    u8 flipX, flipY, frameIndexOffset;
} EfxSpriteElementDrawView;

void EfxElement_DrawSpriteResource(EfxSpriteElementDrawView *element, void *releaseArgument)
{
    EfxSpriteDrawWorkspace drawWorkspace;
    EfxSpriteResourceParametersView *resourceParameters;
    s32 x, y, c;
    s32 projectedPositionDelta;
    if (element->b0 == 0) return;
    resourceParameters = element->resourceParameters;
    if (resourceParameters->spriteResourceKey == 0) return;
    if ((((EfxSpriteResourceFlagView *)resourceParameters)->alignRotationToPositionDelta)) {
        s32 ta, tb;
        tb = (s32)(((s64)element->positionDeltaZ * 0x800 + 0x800) >> 12);
        ta = (s32)(((s64)element->positionDeltaY * 0xddb + 0x800) >> 12);
        projectedPositionDelta = ta - tb;
        if (projectedPositionDelta < 0) x = -projectedPositionDelta; else x = projectedPositionDelta;
        c = element->positionDeltaX;
        if (c < 0) x -= c; else x += c;
        if (x < 5) {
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
    drawWorkspace.drawParameters.a = resourceParameters->f49a;
    drawWorkspace.drawParameters.v20 = *(V16 *)((u8 *)element + 0xf0);
    drawWorkspace.drawParameters.v10 = *(V16 *)((u8 *)element + 0x100);
    drawWorkspace.drawParameters.useCameraAxes = resourceParameters->f4ag;
    drawWorkspace.drawParameters.flipX = element->flipX;
    drawWorkspace.drawParameters.flipY = element->flipY;
    drawWorkspace.drawParameters.f42 = resourceParameters->f48;
    c = Curve_EvaluateLinearIntegerChannel((u8 *)resourceParameters + 0x30, element->evaluationIndex);
    y = c >> 31;
    gEfxDrawControlCode.f0 = resourceParameters->f49a;
    gEfxDrawControlCode.f8 = c;
    gEfxDrawControlCode.fc = y;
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
        drawWorkspace.drawParameters.f44 = element->f24c;
        drawWorkspace.drawParameters.useFixedDepth = resourceParameters->f170 & 1;
        drawWorkspace.drawParameters.reverseTextureU = ((u8 *)element)[0x25d] & 1;
        drawWorkspace.drawParameters.b8 = (u8)((EfxSpriteResourceFlagView *)resourceParameters)->f13 & 1;
        drawWorkspace.drawParameters.f4c = gEfxCurrentInstance->f214;
        drawWorkspace.drawParameters.f50 = gEfxCurrentInstance->f218;
        c = Efx_DrawSpriteResourceFrame(resourceParameters->spriteResource, &drawWorkspace.drawParameters, ((EfxSpriteResourceFlagView *)resourceParameters)->wrapFrameIndex);
        if (((EfxSpriteResourceFlagView *)resourceParameters)->wrapFrameIndex) return;
        if (!((EfxSpriteResourceFlagView *)resourceParameters)->releaseWhenFrameUnavailable) return;
        if (c != 0) return;
        EfxElement_ReleaseThunk(element, releaseArgument);
    } else {
        u8 *sequenceEntry = Efx_GetSpriteSequenceEntryForPlaybackState(resourceParameters->spriteSequenceResource, (u8 *)element + 0x259);
        if (sequenceEntry == 0) {
            EfxElement_ReleaseThunk(element, releaseArgument);
            return;
        }
        drawWorkspace.drawParameters.frameIndex = *(s16 *)(sequenceEntry + 0xa);
        drawWorkspace.drawParameters.frameOffsetX = *(s32 *)sequenceEntry;
        drawWorkspace.drawParameters.frameOffsetY = *(s32 *)(sequenceEntry + 4);
        drawWorkspace.drawParameters.f44 = element->f24c;
        drawWorkspace.drawParameters.useFixedDepth = resourceParameters->f170 & 1;
        drawWorkspace.drawParameters.reverseTextureU = ((u8 *)element)[0x25d] & 1;
        drawWorkspace.drawParameters.b8 = (u8)((EfxSpriteResourceFlagView *)resourceParameters)->f13 & 1;
        drawWorkspace.drawParameters.f4c = gEfxCurrentInstance->f214;
        drawWorkspace.drawParameters.f50 = gEfxCurrentInstance->f218;
        Efx_DrawSpriteResourceFrame(resourceParameters->spriteResource, &drawWorkspace.drawParameters, 0);
    }
}
