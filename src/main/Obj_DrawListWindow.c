#include "types.h"
#pragma opt_strength_reduction off
#define TEXP(f, a, s, t) ((a >> 3) | (f << 26) | (s << 20) | (t << 23) | 0x20000000)
#define R(a) (*(vu32 *)(a))

extern u32 *Obj_GetChoiceIndicatorDrawInfo(void);
extern u8 *UiTexture_FindByName(const void *textureKey);
extern u32 UiTexture_GetPaletteAddress(u8 *texture, s32 paletteIndex);
extern void Obj_DrawWindowFrame(void *window, s32 depthOffset);
extern void UiScrollbar_InitDrawInfo(void *drawInfo, void *sourceWindow);
extern void UiScrollbar_Draw(void *drawInfo);
extern s32 Obj_GetWindowPaletteIndex();
extern const u8 gObjListWindowThreePieceOverlayDrawTextureNameStorage[];
extern const u8 gObjListWindowTwoPieceOverlayDrawTextureNameStorage[];

typedef struct {
    s32 depthZ;
    s16 drawX;
    s16 drawY;
    u8 heightPixels;
    u8 visibleChoiceRowCount;
    u16 choiceCount;
    u16 firstVisibleChoiceIndex;
    u8 trackColorIndex;
    u8 thumbColorIndex;
} ListWindowScrollbarDrawInfo;

typedef struct {
    u8 p0[0x10]; s16 windowOriginX; s16 windowOriginY; u16 windowWidthPixels; u8 windowHeightPixels;
    u8 p17[0x1a8 - 0x17]; s32 frameScaleFx12;
} ListWindowRenderPrefix;

static inline u32 PK(u32 hi, u32 lo)
{
    s16 h = (s32)hi >> 8;
    s16 l = (s32)lo >> 8;
    return (u16)l | ((u32)(u16)h << 16);
}

static inline void Tr(s32 x, s32 y, s32 z)
{
    R(0x4000470) = x;
    R(0x4000470) = y;
    R(0x4000470) = z;
}

#define ENT_BODY(B) \
        { \
            u8 *e = o + B + i * 0x28; \
            *q = 0; \
            Tr(e[1], e[2], 0); \
            R(0x4000488) = PK(*(u32 *)(e + 0x18), *(u32 *)(e + 8)); \
            R(0x400048c) = 0; \
            R(0x400048c) = 0; \
            R(0x4000488) = PK(*(u32 *)(e + 0x1c), *(u32 *)(e + 0xc)); \
            R(0x400048c) = e[6] << 16; \
            R(0x400048c) = 0; \
            R(0x4000488) = PK(*(u32 *)(e + 0x20), *(u32 *)(e + 0x10)); \
            R(0x400048c) = (((u32)e[5] << 16) >> 16) | ((u32)e[6] << 16); \
            R(0x400048c) = 0; \
            R(0x4000488) = PK(*(u32 *)(e + 0x24), *(u32 *)(e + 0x14)); \
            R(0x400048c) = e[5]; \
            R(0x400048c) = 0; \
            R(0x4000448) = 1; \
            i++; \
        }

void Obj_DrawListWindow(u8 *o)
{
    ListWindowScrollbarDrawInfo scrollbarDrawInfo;
    u32 overlayPaletteAddress;
    u8 *ent;
    s32 visibleRowIndex;
    s32 scaleCenterOffsetXFx12;
    u8 *overlayTexture;
    s32 scaleCenterOffsetYFx12;
    s32 frameScaleFx12;
    s32 choiceIndicatorOffsetX;
    u32 *choiceIndicatorDrawInfo;

    choiceIndicatorDrawInfo = Obj_GetChoiceIndicatorDrawInfo();
    choiceIndicatorOffsetX = 0;
    if (*(s32 *)(o + 0x67c) == 1) {
        u32 overlayTextureFormat;
        u32 overlayTextureWidthCode;
        u32 overlayTextureAddress;
        u32 overlayTextureHeightCode;
        s32 i;
        vu32 *q;
        overlayTexture = UiTexture_FindByName(gObjListWindowThreePieceOverlayDrawTextureNameStorage);
        overlayTextureFormat = overlayTexture[6]; overlayTextureWidthCode = overlayTexture[0x10]; overlayTextureAddress = *(u32 *)(overlayTexture + 0x38); overlayTextureHeightCode = overlayTexture[0x11];
        overlayPaletteAddress = UiTexture_GetPaletteAddress(overlayTexture, 0);
        R(0x40004a8) = TEXP(overlayTextureFormat, overlayTextureAddress, overlayTextureWidthCode, overlayTextureHeightCode);
        R(0x40004a4) = 0x1b1f00c0;
        R(0x40004ac) = overlayPaletteAddress >> (4 - (overlayTextureFormat == 2));
        R(0x4000480) = 0x7fff;
        R(0x4000440) = 1;
        q = (vu32 *)0x4000444; *q = 0;
        frameScaleFx12 = ((ListWindowRenderPrefix *)o)->frameScaleFx12;
        scaleCenterOffsetXFx12 = (((ListWindowRenderPrefix *)o)->windowWidthPixels >> 1) * (0x1000 - frameScaleFx12);
        scaleCenterOffsetYFx12 = (((ListWindowRenderPrefix *)o)->windowHeightPixels >> 1) * (0x1000 - frameScaleFx12);
        Tr((scaleCenterOffsetXFx12 + (((ListWindowRenderPrefix *)o)->windowOriginX << 12)) >> 12, (scaleCenterOffsetYFx12 + (((ListWindowRenderPrefix *)o)->windowOriginY << 12)) >> 12, -0x190);
        R(0x4000500) = 1;
        i = 0;
        goto c1;
b1:
        ENT_BODY(0x834) q = (vu32 *)0x4000444;
c1:
        if (i < 3) goto b1;
        R(0x4000504) = 0;
        R(0x4000448) = 1;
    } else if (*(s32 *)(o + 0x67c) == 2) {
        u32 overlayTextureFormat;
        u32 overlayTextureWidthCode;
        u32 overlayTextureHeightCode;
        u32 overlayTextureAddress;
        u32 secondPaletteByteOffset;
        s32 i;
        vu32 *q;
        overlayTexture = UiTexture_FindByName(gObjListWindowTwoPieceOverlayDrawTextureNameStorage);
        overlayTextureFormat = overlayTexture[6]; overlayTextureWidthCode = overlayTexture[0x10]; overlayTextureAddress = *(u32 *)(overlayTexture + 0x38); overlayTextureHeightCode = overlayTexture[0x11]; secondPaletteByteOffset = *(u16 *)(overlayTexture + 0x12);
        overlayPaletteAddress = UiTexture_GetPaletteAddress(overlayTexture, 0);
        overlayPaletteAddress += secondPaletteByteOffset;
        R(0x40004a8) = TEXP(overlayTextureFormat, overlayTextureAddress, overlayTextureWidthCode, overlayTextureHeightCode);
        R(0x40004a4) = 0x1b1f00c0;
        R(0x40004ac) = overlayPaletteAddress >> (4 - (overlayTextureFormat == 2));
        R(0x4000480) = 0x7fff;
        R(0x4000440) = 1;
        q = (vu32 *)0x4000444; *q = 0;
        frameScaleFx12 = ((ListWindowRenderPrefix *)o)->frameScaleFx12;
        scaleCenterOffsetXFx12 = (((ListWindowRenderPrefix *)o)->windowWidthPixels >> 1) * (0x1000 - frameScaleFx12);
        scaleCenterOffsetYFx12 = (((ListWindowRenderPrefix *)o)->windowHeightPixels >> 1) * (0x1000 - frameScaleFx12);
        Tr((scaleCenterOffsetXFx12 + (((ListWindowRenderPrefix *)o)->windowOriginX << 12)) >> 12, (scaleCenterOffsetYFx12 + (((ListWindowRenderPrefix *)o)->windowOriginY << 12)) >> 12, -0x190);
        R(0x4000500) = 1;
        i = 0;
        goto c2;
b2:
        ENT_BODY(0x8ac) q = (vu32 *)0x4000444;
c2:
        if (i < 2) goto b2;
        R(0x4000504) = 0;
        R(0x4000448) = 1;
        choiceIndicatorOffsetX = 6;
    }
    Obj_DrawWindowFrame(o, 0x190);
    if (*(u16 *)(o + 0x832) == 0) return;
    R(0x4000440) = 1;
    R(0x4000444) = 0;
    Tr(((ListWindowRenderPrefix *)o)->windowOriginX, ((ListWindowRenderPrefix *)o)->windowOriginY, -0x12c);
    R(0x40004a8) = TEXP(choiceIndicatorDrawInfo[0], choiceIndicatorDrawInfo[3], choiceIndicatorDrawInfo[1], choiceIndicatorDrawInfo[2]);
    R(0x40004a4) = 0x1f00c0;
    R(0x40004ac) = choiceIndicatorDrawInfo[4] >> (4 - (choiceIndicatorDrawInfo[0] == 2));
    R(0x4000480) = 0x7fff;
    R(0x4000500) = 1;
    visibleRowIndex = 0;
    goto cj;
bj:
    if (visibleRowIndex == o[0x68c]) goto out;
    if (*(s32 *)(o + 0x20c) != 0 && visibleRowIndex == o[0x264]) {
        R(0x4000470) = 0;
        R(0x4000470) = 0xe;
        R(0x4000470) = 0;
    }
    R(0x4000444) = 0;
    if (*(s32 *)(o + 0x67c) == 0) {
        s32 indicatorRowOffsetY;
        if (*(s32 *)(o + 0x1b0) == 0) {
            if (*(s32 *)(o + 0x684) == 0) indicatorRowOffsetY = 2; else indicatorRowOffsetY = 4;
        } else {
            if (*(s32 *)(o + 0x684) == 0) indicatorRowOffsetY = 0xe; else indicatorRowOffsetY = 0xd;
        }
        R(0x4000470) = choiceIndicatorOffsetX + 6;
        R(0x4000470) = indicatorRowOffsetY + ((visibleRowIndex << 4) + 4);
        R(0x4000470) = 0;
    } else if (*(s32 *)(o + 0x67c) == 1) {
        if (visibleRowIndex == 0) {
            R(0x4000470) = choiceIndicatorOffsetX + 6;
            R(0x4000470) = 0x12;
            R(0x4000470) = 0;
        } else {
            R(0x4000470) = choiceIndicatorOffsetX + 6;
            R(0x4000470) = (visibleRowIndex << 4) + 0x16;
            R(0x4000470) = 0;
        }
    } else if (*(s32 *)(o + 0x67c) == 2) {
        R(0x4000470) = choiceIndicatorOffsetX + 6;
        R(0x4000470) = (visibleRowIndex << 4) + 0x15;
        R(0x4000470) = 0;
    }
    if (visibleRowIndex == o[0x68f] && *(s32 *)(o + 0x1a4) != 1) {
        R(0x4000488) = PK(choiceIndicatorDrawInfo[0x44 / 4], choiceIndicatorDrawInfo[0x24 / 4]);
        R(0x400048c) = 0;
        R(0x400048c) = 0;
        R(0x4000488) = PK(choiceIndicatorDrawInfo[0x48 / 4], choiceIndicatorDrawInfo[0x28 / 4]);
        R(0x400048c) = 0x80000;
        R(0x400048c) = 0;
        R(0x4000488) = PK(choiceIndicatorDrawInfo[0x4c / 4], choiceIndicatorDrawInfo[0x2c / 4]);
        R(0x400048c) = 0x80008;
        R(0x400048c) = 0;
        R(0x4000488) = PK(choiceIndicatorDrawInfo[0x50 / 4], choiceIndicatorDrawInfo[0x30 / 4]);
        R(0x400048c) = 8;
        R(0x400048c) = 0;
    } else {
        R(0x4000488) = PK(choiceIndicatorDrawInfo[0x34 / 4], choiceIndicatorDrawInfo[0x14 / 4]);
        R(0x400048c) = 0;
        R(0x400048c) = 0;
        R(0x4000488) = PK(choiceIndicatorDrawInfo[0x38 / 4], choiceIndicatorDrawInfo[0x18 / 4]);
        R(0x400048c) = 0x80000;
        R(0x400048c) = 0;
        R(0x4000488) = PK(choiceIndicatorDrawInfo[0x3c / 4], choiceIndicatorDrawInfo[0x1c / 4]);
        R(0x400048c) = 0x80008;
        R(0x400048c) = 0;
        R(0x4000488) = PK(choiceIndicatorDrawInfo[0x40 / 4], choiceIndicatorDrawInfo[0x20 / 4]);
        R(0x400048c) = 8;
        R(0x400048c) = 0;
    }
    R(0x4000448) = 1;
    visibleRowIndex++;
cj:
    if (visibleRowIndex < o[0x68d]) goto bj;
out:
    R(0x4000504) = 0;
    if (o[0x698] != 0) {
        UiScrollbar_InitDrawInfo(&scrollbarDrawInfo, o);
        scrollbarDrawInfo.drawX = ((ListWindowRenderPrefix *)o)->windowWidthPixels - 0xb;
        scrollbarDrawInfo.drawY = *(s16 *)(o + 0x904);
        scrollbarDrawInfo.depthZ = 0;
        if (Obj_GetWindowPaletteIndex() == 0) {
            scrollbarDrawInfo.trackColorIndex = 0x2c;
            scrollbarDrawInfo.thumbColorIndex = 0x2d;
        } else {
            scrollbarDrawInfo.trackColorIndex = 0x2e;
            scrollbarDrawInfo.thumbColorIndex = 0x2f;
        }
        UiScrollbar_Draw(&scrollbarDrawInfo);
    }
    R(0x4000448) = 1;
}
