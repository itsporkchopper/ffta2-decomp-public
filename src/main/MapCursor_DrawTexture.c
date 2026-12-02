#include "types.h"
#pragma opt_propagation off
typedef struct { u16 textureX, textureY, width, height; } UiTextureRect;
typedef struct { u8 p0[6]; u8 textureFormat; u8 p7[9]; u8 textureWidthCode; u8 textureHeightCode; u8 p12[0x26]; u32 textureAddress; } UiTextureInfo;
typedef struct { s32 x, y, z; } VecFx32;
extern const u8 gSwordCursorTextureName[];
extern UiTextureInfo *UiTexture_FindByName(const void *k);
extern UiTextureRect *UiTexture_GetRect(UiTextureInfo *t, s32 i);
extern u32 UiTexture_GetPaletteAddress(UiTextureInfo *t, s32 z);
#define REG(a) (*(vu32 *)(a))
static inline void G3_TexImageParam(u32 fmt, u32 gen, u32 s, u32 t, u32 rep, u32 flip, u32 pl0, u32 addr)
{ REG(0x40004a8) = (addr >> 3) | (fmt << 26) | (gen << 30) | (s << 20) | (t << 23) | (rep << 16) | (flip << 18) | (pl0 << 29); }
static inline void G3_TexPlttBase(u32 addr, u32 fmt) { REG(0x40004ac) = addr >> (4 - (fmt == 2)); }
static inline void G3_PolygonAttr(u32 light, u32 mode, u32 cull, u32 id, u32 alpha, u32 misc)
{ REG(0x40004a4) = light | (mode << 4) | (cull << 6) | misc | (id << 24) | (alpha << 16); }
static inline void G3_Color(u32 c) { REG(0x4000480) = c; }
static inline void G3_MtxMode(u32 m) { REG(0x4000440) = m; }
static inline void G3_PushMtx(void) { REG(0x4000444) = 0; }
static inline void G3_PopMtx(s32 n) { REG(0x4000448) = n; }
static inline void G3_Translate(s32 x, s32 y, s32 z) { REG(0x4000470) = x; REG(0x4000470) = y; REG(0x4000470) = z; }
static inline void G3_Begin(u32 p) { REG(0x4000500) = p; }
static inline void G3_End(void) { REG(0x4000504) = 0; }
static inline void G3_TexCoord(s32 s, s32 t) { REG(0x4000488) = (u32)(u16)(s16)(s >> 8) | ((u32)(u16)(s16)(t >> 8) << 16); }
static inline void G3_Vtx(s16 x, s16 y, s16 z) { REG(0x400048c) = (u32)(u16)x | ((u32)(u16)y << 16); REG(0x400048c) = (u32)(u16)z; }
void MapCursor_DrawTexture(VecFx32 *position) {
    UiTextureInfo *texture;
    UiTextureRect *rect;
    u32 textureX, textureY, width, height;
    texture = UiTexture_FindByName(gSwordCursorTextureName);
    rect = UiTexture_GetRect(texture, 0);
    textureX = rect ? rect->textureX : 0;
    textureY = rect ? rect->textureY : 0;
    width = rect ? rect->width : 0;
    height = rect ? rect->height : 0;
    G3_TexImageParam(texture->textureFormat, 0, texture->textureWidthCode, texture->textureHeightCode, 0, 0, 1, texture->textureAddress);
    G3_TexPlttBase(UiTexture_GetPaletteAddress(texture, 0), texture->textureFormat);
    G3_PolygonAttr(0, 0, 3, 0, 31, 0);
    G3_Color(0x7fff);
    G3_MtxMode(1);
    G3_PushMtx();
    G3_Translate(position->x - (width >> 1), position->y, 0x7b94c);
    G3_Begin(1);
    G3_TexCoord(textureX << 12, textureY << 12);
    G3_Vtx(0, 0, 0);
    G3_TexCoord(textureX << 12, (textureY + height) << 12);
    G3_Vtx(0, height, 0);
    G3_TexCoord((textureX + width) << 12, (textureY + height) << 12);
    G3_Vtx(width, height, 0);
    G3_TexCoord((textureX + width) << 12, textureY << 12);
    G3_Vtx(width, 0, 0);
    G3_End();
    G3_PopMtx(1);
}
