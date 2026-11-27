#pragma optimization_level 2
#include "types.h"

typedef struct { s16 x, y, z; } V3s;
typedef struct { s32 x, y, z; } V3;
typedef struct { s32 x, y, z, w; } V4;
typedef union { u32 w; struct { u8 r, g, b, a; } c; } Col;
typedef struct { s32 textureAddress, paletteAddress; u8 textureFormat, textureWidthShift, textureHeightShift; } Q144;
typedef struct { u32 polygonMode; u8 alpha; u32 c, textureFormat, textureCoordinateMode, f, g, textureRepeatFlags, i, j, textureAddress, paletteFormat, paletteAddress; } SA;
typedef struct { V3s v[4]; } Quad;
typedef struct { V3 v[4]; } UV;
typedef struct { s32 m[16]; } M44;

typedef struct {
    u8 p0[0x34];
    u8 col[0x44];
    u8 tr78[0x10];
    u8 type;
    u8 p89[0xb4 - 0x89];
    s32 mode;
    u8 pb8[0xd8 - 0xb8];
} E;

typedef struct {
    u8 p0[0x84];
    u8 col[0x84];
    E ent[2];
    u8 n;
    u8 p2b9;
    u8 f0 : 1;
    u8 f1 : 1;
    u8 f2 : 1;
} G;

typedef struct {
    u8 pb[0];
    u8 p1[0xf];
    G *g;
    u8 p14[0x14];
    s32 f28;
    u8 p2c[0x1d0 - 0x2c];
    Col f1d0;
    u8 p1d4[0x200 - 0x1d4];
    s32 f200;
    u8 p204[0x20c - 0x204];
    s32 f20c;
    s16 h210, h212, h214;
    u8 p216[2];
    struct { s32 x, y; } off[2];
    u8 p228[0x428 - 0x228];
    s16 x[0x20];
    s16 y[0x20];
} A;

extern void MTX_Identity44_(M44 *);
extern Col Curve_EvaluateColorChannels(void *, s32);
extern void Color_MultiplyRgbaBytes(Col *, Col *, Col *);
extern s32 Scene_GetCurrentId(void);
extern s32 DualScreen3D_IsEnabled(void);
extern s32 Map_GetViewPosition(s16 *, s16 *);
extern u8 Graphics_AdvancePolygonId(void);
extern void *EfxElementResource_GetComponentTextureData(E *, Q144 *, void *, s32);
extern s32 Curve_EvaluateChannel(void *, s32);
extern V4 Curve_EvaluateVector(E *, s32);
extern void VEC_Fx16Normalize(V3s *, V3s *);
extern void *Graphics_GetProjectionMatrix(void);
extern u8 *Graphics_GetDepthScaledViewMatrix(void);
extern void Graphics_QueueSolidFourVertexPrimitive(SA *, M44 *, Quad *, u32, s32, s32, void *, u8 *, s32);
extern void Graphics_QueueTexturedFourVertexPrimitive(SA *, M44 *, Quad *, u32, UV *, s32, s32, s32, s32, void *, u8 *, s32);

#define NRM(p) if ((p).x != 0 || (p).y != 0 || (p).z != 0) VEC_Fx16Normalize(&(p), &(p))
#define DIRV(p, hi, lo) { s16 dy = a->y[hi] - a->y[lo]; s16 dx = a->x[hi] - a->x[lo]; (p).x = dx; (p).z = 0; (p).y = dy; NRM(p); }
static inline s32 FX_Mul(s32 a, s32 b) { return (s32)(((s64)a * b + 0x800) >> 12); }
#define FXC(v) ((s32)((v) > 0.0f ? 0.5f + 4096.0f * (v) : 4096.0f * (v) - 0.5f))

void EfxElement_DrawRibbonSegments(A *a)
{
    SA drawParameters;
    Q144 textureInfo;
    Quad segmentQuad;
    UV textureCoordinates;
    M44 drawMatrix;
    V3s solidDirections[5];
    V4 textureCoordinateVector;
    V3s texturedDirections[5];
    Col ribbonColor;
    Col componentColor;
    s16 viewOffsetX;
    s16 viewOffsetY;
    float textureUScale;
    float textureVScale;
    E *componentResource;
    s32 midpointHalfWidth;
    s32 pointCount;
    s32 solidSegmentIndex;
    s32 texturedSegmentIndex;
    G *ribbonParameters;
    s16 segmentHalfWidth;
    s32 componentIndex;
    u16 packedColor;
    s32 textureUStep;
    s16 firstHalfWidthStep;
    s16 secondHalfWidthStep;
    s32 polygonId;

    MTX_Identity44_(&drawMatrix);
    if (a->pb[0] == 0) return;
    ribbonParameters = a->g;
    pointCount = ribbonParameters->n;
    midpointHalfWidth = a->h212;
    firstHalfWidthStep = (s16)((midpointHalfWidth - a->h210) / pointCount * 2);
    secondHalfWidthStep = (s16)((a->h214 - midpointHalfWidth) / pointCount * 2);
    ribbonColor = Curve_EvaluateColorChannels(ribbonParameters->col, a->f28);
    if (a->f1d0.w != 0x10101010) Color_MultiplyRgbaBytes(&ribbonColor, &ribbonColor, &a->f1d0);
    if (ribbonColor.c.a == 0) return;
    if (Scene_GetCurrentId() == 2) {
        if (DualScreen3D_IsEnabled() == 0) {
            Map_GetViewPosition(&viewOffsetX, &viewOffsetY);
        } else {
            viewOffsetX = -0x80;
            viewOffsetY = -0x60;
        }
        viewOffsetX = viewOffsetX + 0x80;
        viewOffsetY = viewOffsetY + 0x60;
        viewOffsetX = viewOffsetX << 5;
        viewOffsetY = viewOffsetY << 5;
    }
    componentIndex = 0;
    goto cj;
bj:
    componentResource = &ribbonParameters->ent[componentIndex];
    if (ribbonParameters->f1) polygonId = 0x20;
    else polygonId = Graphics_AdvancePolygonId();
    componentColor = Curve_EvaluateColorChannels(componentResource->col, a->f28);
    if (ribbonColor.w != 0x10101010) Color_MultiplyRgbaBytes(&componentColor, &componentColor, &ribbonColor);
    packedColor = (u16)(componentColor.c.r | (componentColor.c.g << 5) | (componentColor.c.b << 10));
    if (componentColor.c.a <= 1) goto nj;
    drawParameters.alpha = componentColor.c.a;
    switch (componentResource->type) {
    case 5: {
        solidSegmentIndex = 0;
        goto c5;
    b5:
        if (solidSegmentIndex < ribbonParameters->n / 2) segmentHalfWidth = (s16)(firstHalfWidthStep * solidSegmentIndex + a->h210);
        else segmentHalfWidth = (s16)(secondHalfWidthStep * (solidSegmentIndex - ribbonParameters->n / 2) + a->h212);
        if (solidSegmentIndex == 0) {
            solidDirections[0].x = 0;
            solidDirections[0].y = 0;
            solidDirections[0].z = 0;
        } else {
            DIRV(solidDirections[0], solidSegmentIndex, solidSegmentIndex - 1);
        }
        DIRV(solidDirections[1], solidSegmentIndex + 1U, solidSegmentIndex);
        if (solidSegmentIndex == ribbonParameters->n - 2) {
            solidDirections[2].x = 0;
            solidDirections[2].y = 0;
            solidDirections[2].z = 0;
        } else {
            DIRV(solidDirections[2], solidSegmentIndex + 2, solidSegmentIndex + 1U);
        }
        solidDirections[3].z = 0;
        solidDirections[3].x = solidDirections[0].x + solidDirections[1].x;
        solidDirections[3].y = solidDirections[0].y + solidDirections[1].y;
        if (solidDirections[3].x != 0 || solidDirections[3].y != 0 || solidDirections[3].z != 0) VEC_Fx16Normalize(&solidDirections[3], &solidDirections[3]);
        solidDirections[4].z = 0;
        solidDirections[4].x = solidDirections[1].x + solidDirections[2].x;
        solidDirections[4].y = solidDirections[1].y + solidDirections[2].y;
        if (solidDirections[4].x != 0 || solidDirections[4].y != 0 || solidDirections[4].z != 0) VEC_Fx16Normalize(&solidDirections[4], &solidDirections[4]);
        segmentQuad.v[0].x = a->x[solidSegmentIndex] - FX_Mul(segmentHalfWidth, solidDirections[3].y) - viewOffsetX;
        segmentQuad.v[0].y = viewOffsetY + (a->y[solidSegmentIndex] + FX_Mul(segmentHalfWidth, solidDirections[3].x));
        segmentQuad.v[0].z = 0;
        segmentQuad.v[1].x = a->x[solidSegmentIndex] + FX_Mul(segmentHalfWidth, solidDirections[3].y) - viewOffsetX;
        segmentQuad.v[1].y = viewOffsetY + (a->y[solidSegmentIndex] - FX_Mul(segmentHalfWidth, solidDirections[3].x));
        segmentQuad.v[1].z = 0;
        segmentQuad.v[2].x = a->x[solidSegmentIndex + 1] - FX_Mul(segmentHalfWidth, solidDirections[4].y) - viewOffsetX;
        segmentQuad.v[2].y = viewOffsetY + (a->y[solidSegmentIndex + 1] + FX_Mul(segmentHalfWidth, solidDirections[4].x));
        segmentQuad.v[2].z = 0;
        segmentQuad.v[3].x = a->x[solidSegmentIndex + 1] + FX_Mul(segmentHalfWidth, solidDirections[4].y) - viewOffsetX;
        segmentQuad.v[3].y = viewOffsetY + (a->y[solidSegmentIndex + 1] - FX_Mul(segmentHalfWidth, solidDirections[4].x));
        segmentQuad.v[3].z = 0;
        if (ribbonParameters->f0) drawMatrix.m[14] = 0x14000;
        else drawMatrix.m[14] = a->f200;
        Graphics_QueueSolidFourVertexPrimitive(&drawParameters, &drawMatrix, &segmentQuad, packedColor, polygonId, a->f20c, Graphics_GetProjectionMatrix(), Graphics_GetDepthScaledViewMatrix(), 2);
        solidSegmentIndex++;
    c5:
        if (!(solidSegmentIndex < ribbonParameters->n - 1)) break;
        goto b5;
    }
    case 2: {
        if (EfxElementResource_GetComponentTextureData(componentResource, &textureInfo, 0, a->f28) == 0) goto nj;
        drawParameters.polygonMode = 0;
        drawParameters.textureFormat = textureInfo.textureFormat;
        drawParameters.textureCoordinateMode = 0;
        drawParameters.f = textureInfo.textureWidthShift - 3;
        drawParameters.g = textureInfo.textureHeightShift - 3;
        if (componentResource->mode == 0) drawParameters.textureRepeatFlags = 3;
        else if (componentResource->mode == 1) drawParameters.textureRepeatFlags = 2;
        else if (componentResource->mode == 4) drawParameters.textureRepeatFlags = 1;
        else if (componentResource->mode == 5) drawParameters.textureRepeatFlags = 0;
        drawParameters.i = 0;
        drawParameters.j = 0;
        drawParameters.textureAddress = textureInfo.textureAddress;
        drawParameters.paletteFormat = textureInfo.textureFormat;
        drawParameters.paletteAddress = textureInfo.paletteAddress;
        if (ribbonParameters->f2 == 1) {
            textureUStep = FX_Mul((1 << (textureInfo.textureWidthShift + 12)) / (ribbonParameters->n - 1), Curve_EvaluateChannel(componentResource->tr78, a->f28));
        } else {
            textureUStep = (1 << (textureInfo.textureWidthShift + 12)) / (ribbonParameters->n - 1);
        }
        textureUScale = 0.01f * (float)(1 << textureInfo.textureWidthShift);
        textureVScale = 0.01f * (float)(1 << textureInfo.textureHeightShift);
        textureCoordinateVector = Curve_EvaluateVector(componentResource, a->f28);
        textureCoordinateVector.x = FX_Mul(textureCoordinateVector.x, FXC(textureUScale));
        textureCoordinateVector.y = FX_Mul(textureCoordinateVector.y, FXC(textureVScale));
        textureCoordinateVector.x += a->off[componentIndex].x;
        textureCoordinateVector.y += a->off[componentIndex].y;
        textureCoordinates.v[0].y = textureCoordinateVector.y;
        textureCoordinates.v[1].y = 1 << (textureInfo.textureHeightShift + 12 + textureCoordinateVector.y);
        textureCoordinates.v[2].y = textureCoordinateVector.y;
        textureCoordinates.v[3].y = 1 << (textureInfo.textureHeightShift + 12 + textureCoordinateVector.y);
        texturedSegmentIndex = 0;
        goto c2;
    lb2:
        if (texturedSegmentIndex < ribbonParameters->n / 2) segmentHalfWidth = (s16)(firstHalfWidthStep * texturedSegmentIndex + a->h210);
        else segmentHalfWidth = (s16)(secondHalfWidthStep * (texturedSegmentIndex - ribbonParameters->n / 2) + a->h212);
        if (texturedSegmentIndex == 0) {
            texturedDirections[0].x = 0;
            texturedDirections[0].y = 0;
            texturedDirections[0].z = 0;
        } else {
            DIRV(texturedDirections[0], texturedSegmentIndex, texturedSegmentIndex - 1);
        }
        DIRV(texturedDirections[1], texturedSegmentIndex + 1U, texturedSegmentIndex);
        if (texturedSegmentIndex == ribbonParameters->n - 2) {
            texturedDirections[2].x = 0;
            texturedDirections[2].y = 0;
            texturedDirections[2].z = 0;
        } else {
            DIRV(texturedDirections[2], texturedSegmentIndex + 2, texturedSegmentIndex + 1U);
        }
        texturedDirections[3].z = 0;
        texturedDirections[3].x = texturedDirections[0].x + texturedDirections[1].x;
        texturedDirections[3].y = texturedDirections[0].y + texturedDirections[1].y;
        if (texturedDirections[3].x != 0 || texturedDirections[3].y != 0 || texturedDirections[3].z != 0) VEC_Fx16Normalize(&texturedDirections[3], &texturedDirections[3]);
        texturedDirections[4].z = 0;
        texturedDirections[4].x = texturedDirections[1].x + texturedDirections[2].x;
        texturedDirections[4].y = texturedDirections[1].y + texturedDirections[2].y;
        if (texturedDirections[4].x != 0 || texturedDirections[4].y != 0 || texturedDirections[4].z != 0) VEC_Fx16Normalize(&texturedDirections[4], &texturedDirections[4]);
        segmentQuad.v[0].x = a->x[texturedSegmentIndex] - FX_Mul(segmentHalfWidth, texturedDirections[3].y) - viewOffsetX;
        segmentQuad.v[0].y = viewOffsetY + (a->y[texturedSegmentIndex] + FX_Mul(segmentHalfWidth, texturedDirections[3].x));
        segmentQuad.v[0].z = 0;
        segmentQuad.v[1].x = a->x[texturedSegmentIndex] + FX_Mul(segmentHalfWidth, texturedDirections[3].y) - viewOffsetX;
        segmentQuad.v[1].y = viewOffsetY + (a->y[texturedSegmentIndex] - FX_Mul(segmentHalfWidth, texturedDirections[3].x));
        segmentQuad.v[1].z = 0;
        segmentQuad.v[2].x = a->x[texturedSegmentIndex + 1] - FX_Mul(segmentHalfWidth, texturedDirections[4].y) - viewOffsetX;
        segmentQuad.v[2].y = viewOffsetY + (a->y[texturedSegmentIndex + 1] + FX_Mul(segmentHalfWidth, texturedDirections[4].x));
        segmentQuad.v[2].z = 0;
        segmentQuad.v[3].x = a->x[texturedSegmentIndex + 1] + FX_Mul(segmentHalfWidth, texturedDirections[4].y) - viewOffsetX;
        segmentQuad.v[3].y = viewOffsetY + (a->y[texturedSegmentIndex + 1] - FX_Mul(segmentHalfWidth, texturedDirections[4].x));
        segmentQuad.v[3].z = 0;
        textureCoordinates.v[0].x = textureUStep * texturedSegmentIndex - textureCoordinateVector.x;
        textureCoordinates.v[1].x = textureUStep * texturedSegmentIndex - textureCoordinateVector.x;
        textureCoordinates.v[2].x = textureUStep * (texturedSegmentIndex + 1) - textureCoordinateVector.x;
        textureCoordinates.v[3].x = textureUStep * (texturedSegmentIndex + 1) - textureCoordinateVector.x;
        if (ribbonParameters->f0) drawMatrix.m[14] = 0x14000;
        else drawMatrix.m[14] = a->f200;
        Graphics_QueueTexturedFourVertexPrimitive(&drawParameters, &drawMatrix, &segmentQuad, packedColor, &textureCoordinates, polygonId, a->f20c, 0, 0, Graphics_GetProjectionMatrix(), Graphics_GetDepthScaledViewMatrix(), 2);
        texturedSegmentIndex++;
    c2:
        if (!(texturedSegmentIndex < ribbonParameters->n - 1)) break;
        goto lb2;
    }
    }
nj:
    componentIndex++;
cj:
    if (componentIndex < 2) goto bj;
}
