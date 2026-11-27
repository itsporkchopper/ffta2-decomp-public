#pragma optimization_level 2
#include "types.h"
#define R(a) (*(vu32 *)(a))
#define REG(a) (*(vu32 *)(a))
static inline void G3_TexImageParam(u32 textureFormat, u32 textureCoordinateGenerationMode, u32 textureWidthSizeCode, u32 textureHeightSizeCode, u32 repeatFlags, u32 flip, u32 pl0, u32 textureAddress)
{ REG(0x40004a8) = (textureAddress >> 3) | (textureFormat << 26) | (textureCoordinateGenerationMode << 30) | (textureWidthSizeCode << 20) | (textureHeightSizeCode << 23) | (repeatFlags << 16) | (flip << 18) | (pl0 << 29); }
static inline void G3_TexPlttBase(u32 paletteAddress, u32 textureFormat) { REG(0x40004ac) = paletteAddress >> (4 - (textureFormat == 2)); }
static inline void G3_PolygonAttr(u32 light, u32 mode, u32 cull, u32 id, u32 alpha, u32 misc)
{ REG(0x40004a4) = light | (mode << 4) | (cull << 6) | misc | (id << 24) | (alpha << 16); }
static inline void G3_Color(u32 c) { REG(0x4000480) = c; }
static inline void G3_MtxMode(u32 m) { REG(0x4000440) = m; }
static inline void G3_PushMtx(void) { REG(0x4000444) = 0; }
static inline void G3_PopMtx(s32 n) { REG(0x4000448) = n; }
static inline void G3_Translate(s32 x, s32 y, s32 z) { REG(0x4000470) = x; REG(0x4000470) = y; REG(0x4000470) = z; }
static inline void G3_Begin(u32 p) { REG(0x4000500) = p; }
static inline void G3_End(void) { REG(0x4000504) = 0; }
#define G3_TexCoord(s, t) (REG(0x4000488) = (u32)(u16)(s16)((s32)(s) >> 8) | ((u32)(u16)(s16)((s32)(t) >> 8) << 16))
#define G3_Vtx(x, y, z) (REG(0x400048c) = (u32)(u16)(s16)(x) | ((u32)(u16)(s16)(y) << 16), REG(0x400048c) = (u32)(u16)(s16)(z))


extern u8 gObjBouncingMessageMarkerTextureNameStorage[];
extern struct { u16 a; u16 b; } gObjTimedTextPauseEntryIndex;
extern const s16 gFxSinCosFirstQuadrantView[8192];
extern u8 *UiTexture_FindByName(void *textureName);
extern u16 *UiTexture_GetRect(u8 *texture, s32 rectIndex);
extern s32 UiTexture_GetPaletteAddress(u8 *texture, s32 paletteIndex);

typedef struct { u8 p0[0x10]; s16 windowX; s16 windowY; u16 windowWidth; } MessageMarkerWindowPlacementView;

void Obj_DrawBouncingMessageMarker(MessageMarkerWindowPlacementView *window, s32 faceTextureEnabled, s32 placementMode)
{
    u8 *markerTexture;
    u16 *markerTextureRect;
    s32 textureUFx12;
    s32 textureVFx12;
    s32 textureWidthFx12;
    s32 textureHeightPixels;
    u32 markerHorizontalInset;
    enum { OFF_MIN = (-2147483647 - 1), OFF_MAX = 2147483647 } faceReservedWidth;
    s32 bounceSineFx12;
    s32 bouncePhase;
    enum { V_MIN = (-2147483647 - 1), V_MAX = 2147483647 } bounceOffsetFx12;
    u32 textureFormat;
    u32 textureWidthSizeCode;
    u32 textureHeightSizeCode;
    u32 textureAddress;
    u32 paletteByteOffset;
    u32 paletteAddress;
    s32 markerTranslationX;
    s32 markerTranslationY;

    markerTexture = UiTexture_FindByName(gObjBouncingMessageMarkerTextureNameStorage);
    markerTextureRect = UiTexture_GetRect(markerTexture, 2);
    textureUFx12 = (markerTextureRect ? markerTextureRect[0] : 0) << 12;
    textureVFx12 = (markerTextureRect ? markerTextureRect[1] : 0) << 12;
    textureWidthFx12 = (markerTextureRect ? markerTextureRect[2] : 0) << 12;
    textureHeightPixels = markerTextureRect ? markerTextureRect[3] : 0;
    textureWidthSizeCode = markerTexture[0x10];
    textureAddress = *(u32 *)(markerTexture + 0x38);
    textureFormat = markerTexture[6];
    textureHeightSizeCode = markerTexture[0x11];
    paletteByteOffset = *(u16 *)(markerTexture + 0x12);
    paletteAddress = UiTexture_GetPaletteAddress(markerTexture, 0);
    paletteAddress += paletteByteOffset;
    faceReservedWidth = 0;
    markerHorizontalInset = faceReservedWidth;
    G3_TexImageParam(textureFormat, 0, textureWidthSizeCode, textureHeightSizeCode, 0, 0, 1, textureAddress);
    R(0x40004a4) = 0x1f00c0;
    G3_TexPlttBase(paletteAddress, textureFormat);
    R(0x4000480) = 0x7fff;
    R(0x4000444) = 0;
    if (faceTextureEnabled != 0) faceReservedWidth = 0x40;
    if (placementMode == 1 || placementMode == 3) markerHorizontalInset = 0x14;
    else markerHorizontalInset = (u8)(markerHorizontalInset + faceReservedWidth);
    gObjTimedTextPauseEntryIndex.b += 0x7d0;
    bouncePhase = gObjTimedTextPauseEntryIndex.b;
    bounceSineFx12 = gFxSinCosFirstQuadrantView[(bouncePhase >> 4) * 2];
    bounceOffsetFx12 = (s32)(((s64)(bounceSineFx12 + 0x1000) * 0x1800 + 0x800) >> 12);
    markerTranslationX = markerHorizontalInset + (window->windowX + ((s32)window->windowWidth - faceReservedWidth - 0x14) / 2) - (textureWidthFx12 >> 13);
    markerTranslationY = window->windowY + 0x32 + ((bounceOffsetFx12 >> 12) & 0xff);
    R(0x4000470) = markerTranslationX;
    R(0x4000470) = markerTranslationY;
    R(0x4000470) = 0x800 - 0x990;
    R(0x4000500) = 1;
    G3_TexCoord(textureUFx12, textureVFx12);
    G3_Vtx(0, 0, 0);
    G3_TexCoord(textureUFx12, textureVFx12 + (textureHeightPixels << 12));
    G3_Vtx(0, 16, 0);
    G3_TexCoord(textureUFx12 + textureWidthFx12, textureVFx12 + (textureHeightPixels << 12));
    G3_Vtx(16, 16, 0);
    G3_TexCoord(textureUFx12 + textureWidthFx12, textureVFx12);
    G3_Vtx(16, 0, 0);
    R(0x4000504) = 0;
    R(0x4000448) = 1;
}
