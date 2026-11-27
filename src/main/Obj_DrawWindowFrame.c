#include "types.h"
#pragma optimization_level 2
#define R(a) (*(vu32 *)(a))
#define REG(a) (*(vu32 *)(a))
static inline void G3_TexImageParam(u32 textureFormat, u32 gen, u32 textureWidthSizeCode, u32 textureHeightSizeCode, u32 repeatFlags, u32 flip, u32 pl0, u32 textureAddress)
{ REG(0x40004a8) = (textureAddress >> 3) | (textureFormat << 26) | (gen << 30) | (textureWidthSizeCode << 20) | (textureHeightSizeCode << 23) | (repeatFlags << 16) | (flip << 18) | (pl0 << 29); }
static inline void G3_TexPlttBase(u32 paletteAddress, u32 textureFormat) { REG(0x40004ac) = paletteAddress >> (4 - (textureFormat == 2)); }
static inline void G3_PolygonAttr(u32 light, u32 mode, u32 cull, u32 id, u32 alpha, u32 misc)
{ REG(0x40004a4) = light | (mode << 4) | (cull << 6) | misc | (id << 24) | (alpha << 16); }
static inline void G3_Color(u32 vertexColor) { REG(0x4000480) = vertexColor; }
static inline void G3_MtxMode(u32 matrixMode) { REG(0x4000440) = matrixMode; }
static inline void G3_PushMtx(void) { REG(0x4000444) = 0; }
static inline void G3_PopMtx(s32 matrixPopCount) { REG(0x4000448) = matrixPopCount; }
static inline void G3_Translate(s32 x, s32 y, s32 z) { REG(0x4000470) = x; REG(0x4000470) = y; REG(0x4000470) = z; }
static inline void G3_Begin(u32 primitiveType) { REG(0x4000500) = primitiveType; }
static inline void G3_End(void) { REG(0x4000504) = 0; }
static inline void G3_TexCoord(s32 textureUFx12, s32 textureVFx12) { REG(0x4000488) = (u32)(u16)(s16)(textureUFx12 >> 8) | ((u32)(u16)(s16)(textureVFx12 >> 8) << 16); }
static inline void G3_Vtx(s16 x, s16 y, s16 z) { REG(0x400048c) = (u32)(u16)x | ((u32)(u16)y << 16); REG(0x400048c) = (u32)(u16)z; }


extern void MI_CpuFill8(void *p, int v, int n);
extern void Graphics_DrawQuadWithVertexColors(void *p);
extern u8 Graphics_AdvancePolygonId(void);

typedef struct { u32 b0 : 1; u32 b1 : 1; u32 drawEnabled : 1; u32 b3 : 1; u32 b4 : 1; u32 b5 : 1; u32 b6 : 1; u32 b7 : 1; u32 backgroundQuadEnabled : 1; } WindowFrameControlView;

typedef struct {
    u8 p0[0xc]; s32 objectKind; s16 windowOriginX; s16 windowOriginY; u16 windowWidthPixels; u8 windowHeightPixels; u8 pad17;
    u8 framePieceStorage[0x168];
    s32 frameTextureFormat; s32 frameTextureWidthSizeCode; s32 frameTextureHeightSizeCode; u32 frameTextureAddress; u32 framePaletteAddress; u8 p194[2]; u8 frameAlpha; u8 backgroundQuadAlpha;
    u8 p198[0xc]; s32 windowStatusCode; s32 frameScaleFx12; s16 frameColor; u8 p1ae[2]; s32 primaryTitleSelector; u8 p1b4[0x58]; s32 secondaryTitleSelector;
    u8 p210[0x60]; WindowFrameControlView windowControlBits;
    u8 p274[0x10c]; s32 framedWindowTransitionMode; u8 p384[0x2fc]; s32 listWindowTransitionMode;
} WindowFrameRenderView;

static inline u32 PK(u32 hi, u32 lo)
{
    s16 h = hi >> 8;
    s16 l = lo >> 8;
    return (u16)l | ((u16)h << 16);
}
void Obj_DrawWindowFrame(WindowFrameRenderView *window, s32 depthOffset)
{
    s32 f = 0;
    u8 *framePiece;
    s32 framePieceIndex;
    u8 k;
    s32 lr;
    s32 r6;
    s16 scaledPieceWidths[9];
    s16 scaledPieceHeights[9];
    u8 backgroundQuadParameters[0x54];
    s32 frameScaleFx12;
    s32 frameOriginX, frameOriginY;
    s32 frameScaleComplementFx12;

    if (window->windowControlBits.drawEnabled == 0) return;
    R(0x4000440) = 1;
    R(0x4000444) = f;
    if (window->windowControlBits.backgroundQuadEnabled == 1) {
        MI_CpuFill8(backgroundQuadParameters, 0, 0x54);
        *(s32 *)(backgroundQuadParameters + 0x20) = 0;
        *(s32 *)(backgroundQuadParameters + 4) = 0xfa;
        *(s32 *)(backgroundQuadParameters + 0xc) = 0x100000;
        *(s16 *)(backgroundQuadParameters + 0x14) = 0;
        *(s16 *)(backgroundQuadParameters + 0x16) = 0;
        *(s16 *)(backgroundQuadParameters + 0x18) = 0;
        *(s16 *)(backgroundQuadParameters + 0x1a) = 0;
        *(s32 *)(backgroundQuadParameters + 0x10) = 0xc0000;
        backgroundQuadParameters[0x1c] = window->backgroundQuadAlpha;
        backgroundQuadParameters[0x1d] = Graphics_AdvancePolygonId();
        Graphics_DrawQuadWithVertexColors(backgroundQuadParameters);
    }
    frameScaleFx12 = window->frameScaleFx12;
    frameScaleComplementFx12 = 0x1000u - frameScaleFx12;
    frameOriginY = ((u32)window->windowOriginY << 12) + ((window->windowHeightPixels >> 1) * frameScaleComplementFx12);
    frameOriginX = ((u32)window->windowOriginX << 12) + ((window->windowWidthPixels >> 1) * frameScaleComplementFx12);
    frameOriginX >>= 12;
    frameOriginY >>= 12;
    R(0x4000470) = frameOriginX;
    R(0x4000470) = frameOriginY;
    R(0x4000470) = 0;
    switch (window->objectKind) {
    case 1:
        if (window->framedWindowTransitionMode != 1 || window->windowStatusCode == 3 || window->windowStatusCode >= 7) f = 1;
        break;
    case 2:
        if (window->listWindowTransitionMode != 3 || window->windowStatusCode == 3 || window->windowStatusCode >= 7) f = 1;
        break;
    default:
        f = 1;
        break;
    }
    if (f != 0 && window->primaryTitleSelector > 1) Graphics_DrawQuadWithVertexColors((u8 *)window + 0x1b4);
    if (f != 0 && window->secondaryTitleSelector > 1) Graphics_DrawQuadWithVertexColors((u8 *)window + 0x210);
    R(0x4000470) = 0;
    R(0x4000470) = 0;
    R(0x4000470) = 0u - depthOffset;
    R(0x40004a8) = (window->frameTextureAddress >> 3) | ((u32)window->frameTextureFormat << 26) | ((u32)window->frameTextureWidthSizeCode << 20) | ((u32)window->frameTextureHeightSizeCode << 23) | 0x30000 | 0x20000000;
    R(0x40004ac) = window->framePaletteAddress >> (4 - (window->frameTextureFormat == 2));
    R(0x40004a4) = 0x1b0000c0 | (window->frameAlpha << 16);
    R(0x4000480) = (u16)window->frameColor;
    R(0x4000500) = 1;
    for (framePieceIndex = 0; framePieceIndex < 9; framePieceIndex++) {
        framePiece = window->framePieceStorage + framePieceIndex * 0x28;
        if (framePiece[0] == 0) break;
        k = 0;
        R(0x4000444) = k;
        frameScaleFx12 = window->frameScaleFx12;
        if (frameScaleFx12 == 0x1000) {
            lr = framePiece[2]; r6 = framePiece[1]; R(0x4000470) = r6; R(0x4000470) = lr; R(0x4000470) = 0;
            G3_TexCoord(*(s32 *)(framePiece + 0x8), *(s32 *)(framePiece + 0x18));
            R(0x400048c) = 0;
            R(0x400048c) = 0;
            G3_TexCoord(*(s32 *)(framePiece + 0xc), *(s32 *)(framePiece + 0x1c));
            R(0x400048c) = framePiece[6] << 16;
            R(0x400048c) = 0;
            G3_TexCoord(*(s32 *)(framePiece + 0x10), *(s32 *)(framePiece + 0x20));
            G3_Vtx(framePiece[5], framePiece[6], 0);
            G3_TexCoord(*(s32 *)(framePiece + 0x14), *(s32 *)(framePiece + 0x24));
            R(0x400048c) = framePiece[5];
            R(0x400048c) = 0;
        } else {
            scaledPieceWidths[framePieceIndex] = (s32)(framePiece[5] * (u32)frameScaleFx12) >> 12;
            scaledPieceHeights[framePieceIndex] = (s32)(framePiece[6] * (u32)frameScaleFx12) >> 12;
            lr = *((u8 *)window + 0x19);
            r6 = *((u8 *)window + 0x1a);
            if (framePieceIndex < 3) {
                for (k = 0; k < framePieceIndex; k++) lr += scaledPieceWidths[k];
            } else if (framePieceIndex < 6) {
                for (k = 3; k < framePieceIndex; k++) lr += scaledPieceWidths[k];
                r6 += scaledPieceHeights[0];
            } else {
                for (k = 6; k < framePieceIndex; k++) lr += scaledPieceWidths[k];
                r6 += scaledPieceHeights[0] + scaledPieceHeights[3];
            }
            R(0x4000470) = lr;
            R(0x4000470) = r6;
            R(0x4000470) = 0;
            G3_TexCoord(*(s32 *)(framePiece + 0x8), *(s32 *)(framePiece + 0x18));
            R(0x400048c) = 0;
            R(0x400048c) = 0;
            G3_TexCoord(*(s32 *)(framePiece + 0xc), *(s32 *)(framePiece + 0x1c));
            R(0x400048c) = (u32)(u16)scaledPieceHeights[framePieceIndex] << 16;
            R(0x400048c) = 0;
            G3_TexCoord(*(s32 *)(framePiece + 0x10), *(s32 *)(framePiece + 0x20));
            R(0x400048c) = ((u32)(u16)scaledPieceHeights[framePieceIndex] << 16) | (u16)scaledPieceWidths[framePieceIndex];
            R(0x400048c) = 0;
            G3_TexCoord(*(s32 *)(framePiece + 0x14), *(s32 *)(framePiece + 0x24));
            R(0x400048c) = (u16)scaledPieceWidths[framePieceIndex];
            R(0x400048c) = 0;
        }
        R(0x4000448) = 1;
    }
    R(0x4000504) = 0;
    R(0x4000448) = 1;
}
