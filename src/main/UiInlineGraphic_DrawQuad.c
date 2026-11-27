#include "types.h"

typedef struct {
    s32 graphicId;
    s32 x;
    s32 y;
    s32 z;
    u8 alpha;
    u8 pad11;
    u16 color;
} UiInlineGraphicDrawParameters;

typedef struct {
    u8 pad0[6];
    u8 textureFormat;
    u8 pad7[9];
    u8 textureWidthCode;
    u8 textureHeightCode;
    u16 h12;
    u8 pad14[0x38 - 0x14];
    u32 textureAddress;
} UiInlineTextureAccess;

typedef struct {
    u16 x, y, width, height;
} UiInlineTextureRect;

typedef struct {
    u32 pad0;
    u8 b4;
} G;

extern s32 (gTextInlineItemIconTextureOffsetStorage[]);
extern s32 (gTextInlineItemIconPaletteOffsets[]);
extern const u8 (gUiInlineGraphicDrawTextureKeyStorage[]);
extern const u8 (gUiInlineGraphicRectIndices[]);
extern const u8 (gUiInlineGraphicPaletteIndexStorage[]);
extern struct { u32 pad0; u8 b4; } gTextInlineGraphicsAndWindowResumeStorage;
extern UiInlineTextureAccess *UiTexture_FindByName(const void *p);
extern UiInlineTextureRect *UiTexture_GetRect(UiInlineTextureAccess *t, s32 i);
extern s32 UiTexture_GetPaletteAddress(UiInlineTextureAccess *t, s32 z);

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
#define G3_TexCoord(s, t) (REG(0x4000488) = (u32)(u16)(s16)((s32)(s) >> 8) | ((u32)(u16)(s16)((s32)(t) >> 8) << 16))
#define G3_Vtx(x, y, z) (REG(0x400048c) = (u32)(u16)(s16)(x) | ((u32)(u16)(s16)(y) << 16), REG(0x400048c) = (u32)(u16)(s16)(z))

#pragma opt_propagation off
void UiInlineGraphic_DrawQuad(UiInlineGraphicDrawParameters *parameters)
{
    u32 fmt;
    UiInlineGraphicDrawParameters *drawParameters = parameters;
    u8 pw;
    u32 textureWidthCode;
    s32 idx;
    s32 py;
    u32 textureHeightCode;
    u32 textureAddress;
    UiInlineTextureAccess *texture;
    s32 id;
    u32 paletteAddress;
    UiInlineTextureRect *textureRect;
    u8 ph;
    u32 sza;
    u32 szb;
    s32 px;

    switch (drawParameters->graphicId) {
    case 10:
    case 11:
        idx = *(volatile s32 *)&drawParameters->graphicId - 10u;
        textureAddress = gTextInlineItemIconTextureOffsetStorage[idx];
        paletteAddress = gTextInlineItemIconPaletteOffsets[idx];
        textureWidthCode = 1;
        py = 0;
        ph = 0x10;
        textureHeightCode = 1;
        px = 0;
        pw = 0x10;
        fmt = 3;
        break;
    default:
        texture = UiTexture_FindByName(gUiInlineGraphicDrawTextureKeyStorage);
        id = drawParameters->graphicId;
        if (id >= 0x19 && id <= 0x1b) {
            gTextInlineGraphicsAndWindowResumeStorage.b4++;
            if (gTextInlineGraphicsAndWindowResumeStorage.b4 == 0xf0) {
                gTextInlineGraphicsAndWindowResumeStorage.b4 = 0;
            }
            textureRect = UiTexture_GetRect(texture, gUiInlineGraphicRectIndices[(u8)((u32)drawParameters->graphicId + ((s32)((u32)gTextInlineGraphicsAndWindowResumeStorage.b4 >> 3) % 3))]);
        } else {
            textureRect = UiTexture_GetRect(texture, gUiInlineGraphicRectIndices[id]);
        }
        szb = texture->h12;
        sza = gUiInlineGraphicPaletteIndexStorage[drawParameters->graphicId];
        fmt = texture->textureFormat;
        textureWidthCode = texture->textureWidthCode;
        textureHeightCode = texture->textureHeightCode;
        textureAddress = texture->textureAddress;
        paletteAddress = sza * szb + UiTexture_GetPaletteAddress(texture, 0);
        px = textureRect ? textureRect->x : 0;
        py = textureRect ? textureRect->y : 0;
        pw = (textureRect ? textureRect->width : 0) & 0xff;
        ph = (textureRect ? textureRect->height : 0) & 0xff;
        break;
    }
    G3_TexImageParam(fmt, 1, textureWidthCode, textureHeightCode, 0, 0, 1, textureAddress);
    G3_TexPlttBase(paletteAddress, fmt);
    G3_PolygonAttr(0, 0, 3, 0x1f, drawParameters->alpha, 0);
    G3_PushMtx();
    G3_Translate(drawParameters->x, drawParameters->y, drawParameters->z);
    G3_Color(drawParameters->color);
    G3_Begin(1);
    G3_TexCoord(px << 12, py << 12);
    G3_Vtx(0, 0, 0);
    G3_TexCoord(px << 12, (py + ph) << 12);
    G3_Vtx(0, ph, 0);
    G3_TexCoord((px + pw) << 12, (py + ph) << 12);
    G3_Vtx(pw, ph, 0);
    G3_TexCoord((px + pw) << 12, py << 12);
    G3_Vtx(pw, 0, 0);
    G3_End();
    G3_PopMtx(1);
}
