#include "types.h"
#pragma opt_propagation off
#pragma opt_common_subs off

typedef struct UiScrollbarDrawInfo {
    s32 z;
    s16 x;
    s16 y;
    u8 height;
    u8 visibleCount;
    u16 totalCount;
    u16 position;
    u8 trackColorIndex;
    u8 thumbColorIndex;
} UiScrollbarDrawInfo;
typedef struct UiScrollbarTextureAccess {
    u8 pad0[6];
    u8 textureFormat;
    u8 pad7[9];
    u8 textureWidthCode;
    u8 textureHeightCode;
    u8 pad12[0x38 - 0x12];
    u32 textureAddress;
} UiScrollbarTextureAccess;
typedef struct UiScrollbarTextureRect { u16 x, y, width, height; } UiScrollbarTextureRect;

extern const u8 gUiScrollbarTextureKeyStorage[];
extern UiScrollbarTextureAccess *UiTexture_FindByName(const void *k);
extern UiScrollbarTextureRect *UiTexture_GetRect(UiScrollbarTextureAccess *t, s32 i);
extern s32 UiTexture_GetPaletteAddress(UiScrollbarTextureAccess *t, s32 z);
extern s32 UiColor_Get(s32 colorIndex);
extern s32 _s32_div_f(s32 a, s32 b);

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
static inline void G3_TexCoord(s32 s, s32 t) { REG(0x4000488) = ((u32)(u16)(s16)(t >> 8) << 16) | (u32)(u16)(s16)(s >> 8); }
static inline void G3_Vtx(s16 x, s16 y, s16 z) { REG(0x400048c) = ((u32)(u16)y << 16) | (u32)(u16)x; REG(0x400048c) = (u32)(u16)z; }

#define W(a, v) (*(vu32 *)(a) = (v))
#define PK(v) ((u32)(u16)((s32)((v) << 8) >> 16))

void UiScrollbar_Draw(UiScrollbarDrawInfo *drawInfo)
{
    u32 height = drawInfo->height;
    u32 k;
    u32 ang;
    u32 visibleCount;
    u32 totalCount;
    u32 thumbHeight;
    s16 topArrowY;
    u16 thumbOffset;
    s16 bottomArrowStartY;
    s32 trackHeight;
    u32 textureRight;
    u32 textureBottom;
    u32 textureTop;
    u32 textureLeft;
    UiScrollbarTextureRect *textureRect;
    s16 arrowLeft;
    s16 arrowRight;
    u32 textureRectX;
    u32 textureRectY;
    u32 textureRectWidth;
    u32 textureRectHeight;
    UiScrollbarTextureAccess *texture;

    if (height == 0) return;
    W(0x40004a4, 0x1f00c0);
    W(0x4000444, 0);
    G3_Translate(drawInfo->x, drawInfo->y + 9, drawInfo->z);
    W(0x4000480, 0x7fff);
    trackHeight = height - 0x12;
    texture = UiTexture_FindByName(gUiScrollbarTextureKeyStorage);
    if (texture != 0) {
        textureRect = UiTexture_GetRect(texture, 0x26);
        textureRectX = textureRect ? textureRect->x : 0;
        textureRectY = textureRect ? textureRect->y : 0;
        textureRectWidth = textureRect ? textureRect->width : 0;
        textureRectHeight = textureRect ? textureRect->height : 0;
        G3_TexImageParam(texture->textureFormat, 0, texture->textureWidthCode, texture->textureHeightCode, 0, 0, 1, texture->textureAddress);
        textureLeft = textureRectX << 12;
        textureTop = textureRectY << 12;
        textureBottom = (textureRectY + textureRectHeight) << 12;
        textureRight = (textureRectX + textureRectWidth) << 12;
        G3_TexPlttBase(UiTexture_GetPaletteAddress(texture, 0), texture->textureFormat);
        arrowLeft = 4 - (textureRectWidth >> 1);
        arrowLeft = (s16)arrowLeft;
        topArrowY = -2 - textureRectHeight;
        topArrowY = (s16)topArrowY;
        arrowRight = textureRectWidth + arrowLeft;
        arrowRight = (s16)arrowRight;
        arrowLeft = (s16)arrowLeft;
        topArrowY = (s16)topArrowY;
        G3_Begin(1);
        G3_TexCoord(textureLeft, textureTop);
        G3_Vtx(arrowLeft, topArrowY, 0);
        G3_TexCoord(textureLeft, textureBottom);
        G3_Vtx(arrowLeft, -2, 0);
        G3_TexCoord(textureRight, textureBottom);
        G3_Vtx(arrowRight, -2, 0);
        G3_TexCoord(textureRight, textureTop);
        G3_Vtx(arrowRight, topArrowY, 0);
        G3_End();
        {
        u32 shiftedTextureTop = textureTop - 0x800;
        u32 shiftedTextureBottom = textureBottom - 0x800;
        s16 bottomArrowEndY;
        s32 bottomArrowEnd;
        G3_Begin(1);
        bottomArrowEnd = trackHeight + textureRectHeight + 2;
        bottomArrowStartY = bottomArrowEnd - textureRectHeight;
        bottomArrowEndY = bottomArrowEnd;
        G3_TexCoord(textureLeft, shiftedTextureBottom);
        G3_Vtx(arrowLeft, bottomArrowStartY, 0);
        G3_TexCoord(textureLeft, shiftedTextureTop);
        G3_Vtx(arrowLeft, bottomArrowEndY, 0);
        G3_TexCoord(textureRight, shiftedTextureTop);
        G3_Vtx(arrowRight, bottomArrowEndY, 0);
        G3_TexCoord(textureRight, shiftedTextureBottom);
        G3_Vtx(arrowRight, bottomArrowStartY, 0);
        G3_End();
        }
    }
    W(0x40004a8, 0x20000000);
    W(0x4000480, UiColor_Get(drawInfo->trackColorIndex));
    W(0x4000500, 1);
    G3_Vtx(0, 0, -80);
    G3_Vtx(0, trackHeight, -80);
    G3_Vtx(8, trackHeight, -80);
    G3_Vtx(8, 0, -80);
    W(0x4000504, 0);
    visibleCount = drawInfo->visibleCount;
    totalCount = drawInfo->totalCount;
    thumbHeight = _s32_div_f(visibleCount * trackHeight, totalCount);
    if (drawInfo->position >= (s32)(totalCount - visibleCount)) {
        thumbOffset = trackHeight - thumbHeight;
    } else {
        thumbOffset = _s32_div_f(drawInfo->position * trackHeight, totalCount);
    }
    W(0x4000470, 0);
    W(0x4000470, (u16)thumbOffset);
    W(0x4000470, 0);
    W(0x40004a4, 0x1f00c0);
    W(0x4000480, UiColor_Get(drawInfo->thumbColorIndex));
    W(0x4000500, 1);
    G3_Vtx(0, 0, 0);
    G3_Vtx(0, thumbHeight, 0);
    G3_Vtx(8, thumbHeight, 0);
    G3_Vtx(8, 0, 0);
    W(0x4000504, 0);
    G3_PopMtx(1);
}
