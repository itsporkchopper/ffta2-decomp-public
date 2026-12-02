#include "obj_window.h"
#pragma opt_strength_reduction off
#define TEXIMAGE_PARAM(f, a, s, t) ((a >> 3) | (f << 26) | (s << 20) | (t << 23) | 0x20000000)
#define REG(a) (*(vu32 *)(a))

extern ObjChoiceIndicatorDrawInfo *Obj_GetChoiceIndicatorDrawInfo(void);
extern u8 *UiTexture_FindByName(const void *textureKey);
extern u32 UiTexture_GetPaletteAddress(u8 *texture, s32 paletteIndex);
extern void Obj_DrawWindowFrame(ObjWindow *window, s32 depthOffset);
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


static inline u32 PK(u32 textureVFx12, u32 textureUFx12)
{
    s16 textureVFx4 = (s32)textureVFx12 >> 8;
    s16 textureUFx4 = (s32)textureUFx12 >> 8;
    return (u16)textureUFx4 | ((u32)(u16)textureVFx4 << 16);
}

static inline void Tr(s32 x, s32 y, s32 z)
{
    REG(0x4000470) = x;
    REG(0x4000470) = y;
    REG(0x4000470) = z;
}

#define DRAW_NEXT_QUAD_PIECE(B) \
        { \
            u8 *quadPiece = (u8 *)&listWindow->B[i]; \
            *matrixPushRegister = 0; \
            Tr(quadPiece[1], quadPiece[2], 0); \
            REG(0x4000488) = PK(*(u32 *)(quadPiece + 0x18), *(u32 *)(quadPiece + 8)); \
            REG(0x400048c) = 0; \
            REG(0x400048c) = 0; \
            REG(0x4000488) = PK(*(u32 *)(quadPiece + 0x1c), *(u32 *)(quadPiece + 0xc)); \
            REG(0x400048c) = quadPiece[6] << 16; \
            REG(0x400048c) = 0; \
            REG(0x4000488) = PK(*(u32 *)(quadPiece + 0x20), *(u32 *)(quadPiece + 0x10)); \
            REG(0x400048c) = (((u32)quadPiece[5] << 16) >> 16) | ((u32)quadPiece[6] << 16); \
            REG(0x400048c) = 0; \
            REG(0x4000488) = PK(*(u32 *)(quadPiece + 0x24), *(u32 *)(quadPiece + 0x14)); \
            REG(0x400048c) = quadPiece[5]; \
            REG(0x400048c) = 0; \
            REG(0x4000448) = 1; \
            i++; \
        }

void Obj_DrawListWindow(ObjListWindow *listWindow)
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
    ObjChoiceIndicatorDrawInfo *choiceIndicatorDrawInfo;

    choiceIndicatorDrawInfo = Obj_GetChoiceIndicatorDrawInfo();
    choiceIndicatorOffsetX = 0;
    if (listWindow->listLayoutMode == 1) {
        u32 overlayTextureFormat;
        u32 overlayTextureWidthCode;
        u32 overlayTextureAddress;
        u32 overlayTextureHeightCode;
        s32 i;
        vu32 *matrixPushRegister;
        overlayTexture = UiTexture_FindByName(gObjListWindowThreePieceOverlayDrawTextureNameStorage);
        overlayTextureFormat = overlayTexture[6]; overlayTextureWidthCode = overlayTexture[0x10]; overlayTextureAddress = *(u32 *)(overlayTexture + 0x38); overlayTextureHeightCode = overlayTexture[0x11];
        overlayPaletteAddress = UiTexture_GetPaletteAddress(overlayTexture, 0);
        REG(0x40004a8) = TEXIMAGE_PARAM(overlayTextureFormat, overlayTextureAddress, overlayTextureWidthCode, overlayTextureHeightCode);
        REG(0x40004a4) = 0x1b1f00c0;
        REG(0x40004ac) = overlayPaletteAddress >> (4 - (overlayTextureFormat == 2));
        REG(0x4000480) = 0x7fff;
        REG(0x4000440) = 1;
        matrixPushRegister = (vu32 *)0x4000444; *matrixPushRegister = 0;
        frameScaleFx12 = listWindow->base.frameScaleFx12;
        scaleCenterOffsetXFx12 = (listWindow->base.width >> 1) * (0x1000 - frameScaleFx12);
        scaleCenterOffsetYFx12 = (listWindow->base.height >> 1) * (0x1000 - frameScaleFx12);
        Tr((scaleCenterOffsetXFx12 + (listWindow->base.x << 12)) >> 12, (scaleCenterOffsetYFx12 + (listWindow->base.y << 12)) >> 12, -0x190);
        REG(0x4000500) = 1;
        i = 0;
        goto c1;
b1:
        DRAW_NEXT_QUAD_PIECE(threePieceOverlayQuads) matrixPushRegister = (vu32 *)0x4000444;
c1:
        if (i < 3) goto b1;
        REG(0x4000504) = 0;
        REG(0x4000448) = 1;
    } else if (listWindow->listLayoutMode == 2) {
        u32 overlayTextureFormat;
        u32 overlayTextureWidthCode;
        u32 overlayTextureHeightCode;
        u32 overlayTextureAddress;
        u32 secondPaletteByteOffset;
        s32 i;
        vu32 *matrixPushRegister;
        overlayTexture = UiTexture_FindByName(gObjListWindowTwoPieceOverlayDrawTextureNameStorage);
        overlayTextureFormat = overlayTexture[6]; overlayTextureWidthCode = overlayTexture[0x10]; overlayTextureAddress = *(u32 *)(overlayTexture + 0x38); overlayTextureHeightCode = overlayTexture[0x11]; secondPaletteByteOffset = *(u16 *)(overlayTexture + 0x12);
        overlayPaletteAddress = UiTexture_GetPaletteAddress(overlayTexture, 0);
        overlayPaletteAddress += secondPaletteByteOffset;
        REG(0x40004a8) = TEXIMAGE_PARAM(overlayTextureFormat, overlayTextureAddress, overlayTextureWidthCode, overlayTextureHeightCode);
        REG(0x40004a4) = 0x1b1f00c0;
        REG(0x40004ac) = overlayPaletteAddress >> (4 - (overlayTextureFormat == 2));
        REG(0x4000480) = 0x7fff;
        REG(0x4000440) = 1;
        matrixPushRegister = (vu32 *)0x4000444; *matrixPushRegister = 0;
        frameScaleFx12 = listWindow->base.frameScaleFx12;
        scaleCenterOffsetXFx12 = (listWindow->base.width >> 1) * (0x1000 - frameScaleFx12);
        scaleCenterOffsetYFx12 = (listWindow->base.height >> 1) * (0x1000 - frameScaleFx12);
        Tr((scaleCenterOffsetXFx12 + (listWindow->base.x << 12)) >> 12, (scaleCenterOffsetYFx12 + (listWindow->base.y << 12)) >> 12, -0x190);
        REG(0x4000500) = 1;
        i = 0;
        goto c2;
b2:
        DRAW_NEXT_QUAD_PIECE(twoPieceOverlayQuads) matrixPushRegister = (vu32 *)0x4000444;
c2:
        if (i < 2) goto b2;
        REG(0x4000504) = 0;
        REG(0x4000448) = 1;
        choiceIndicatorOffsetX = 6;
    }
    Obj_DrawWindowFrame(&listWindow->base, 0x190);
    if (listWindow->choiceIndicatorsVisible == 0) return;
    REG(0x4000440) = 1;
    REG(0x4000444) = 0;
    Tr(listWindow->base.x, listWindow->base.y, -0x12c);
    REG(0x40004a8) = TEXIMAGE_PARAM(choiceIndicatorDrawInfo->textureFormat, choiceIndicatorDrawInfo->textureAddress, choiceIndicatorDrawInfo->textureWidthSizeCode, choiceIndicatorDrawInfo->textureHeightSizeCode);
    REG(0x40004a4) = 0x1f00c0;
    REG(0x40004ac) = choiceIndicatorDrawInfo->paletteAddress >> (4 - (choiceIndicatorDrawInfo->textureFormat == 2));
    REG(0x4000480) = 0x7fff;
    REG(0x4000500) = 1;
    visibleRowIndex = 0;
    goto cj;
bj:
    if (visibleRowIndex == listWindow->choiceCount) goto out;
    if (listWindow->base.titles[1].titleSelector != 0 && visibleRowIndex == listWindow->base.titles[1].rowIndex) {
        REG(0x4000470) = 0;
        REG(0x4000470) = 0xe;
        REG(0x4000470) = 0;
    }
    REG(0x4000444) = 0;
    if (listWindow->listLayoutMode == 0) {
        s32 indicatorRowOffsetY;
        if (listWindow->base.titles[0].titleSelector == 0) {
            if (listWindow->frameStyleSelector == 0) indicatorRowOffsetY = 2; else indicatorRowOffsetY = 4;
        } else {
            if (listWindow->frameStyleSelector == 0) indicatorRowOffsetY = 0xe; else indicatorRowOffsetY = 0xd;
        }
        REG(0x4000470) = choiceIndicatorOffsetX + 6;
        REG(0x4000470) = indicatorRowOffsetY + ((visibleRowIndex << 4) + 4);
        REG(0x4000470) = 0;
    } else if (listWindow->listLayoutMode == 1) {
        if (visibleRowIndex == 0) {
            REG(0x4000470) = choiceIndicatorOffsetX + 6;
            REG(0x4000470) = 0x12;
            REG(0x4000470) = 0;
        } else {
            REG(0x4000470) = choiceIndicatorOffsetX + 6;
            REG(0x4000470) = (visibleRowIndex << 4) + 0x16;
            REG(0x4000470) = 0;
        }
    } else if (listWindow->listLayoutMode == 2) {
        REG(0x4000470) = choiceIndicatorOffsetX + 6;
        REG(0x4000470) = (visibleRowIndex << 4) + 0x15;
        REG(0x4000470) = 0;
    }
    if (visibleRowIndex == listWindow->selectionRowWithinView && listWindow->base.statusCode != 1) {
        REG(0x4000488) = PK(choiceIndicatorDrawInfo->textureV[1][0], choiceIndicatorDrawInfo->textureU[1][0]);
        REG(0x400048c) = 0;
        REG(0x400048c) = 0;
        REG(0x4000488) = PK(choiceIndicatorDrawInfo->textureV[1][1], choiceIndicatorDrawInfo->textureU[1][1]);
        REG(0x400048c) = 0x80000;
        REG(0x400048c) = 0;
        REG(0x4000488) = PK(choiceIndicatorDrawInfo->textureV[1][2], choiceIndicatorDrawInfo->textureU[1][2]);
        REG(0x400048c) = 0x80008;
        REG(0x400048c) = 0;
        REG(0x4000488) = PK(choiceIndicatorDrawInfo->textureV[1][3], choiceIndicatorDrawInfo->textureU[1][3]);
        REG(0x400048c) = 8;
        REG(0x400048c) = 0;
    } else {
        REG(0x4000488) = PK(choiceIndicatorDrawInfo->textureV[0][0], choiceIndicatorDrawInfo->textureU[0][0]);
        REG(0x400048c) = 0;
        REG(0x400048c) = 0;
        REG(0x4000488) = PK(choiceIndicatorDrawInfo->textureV[0][1], choiceIndicatorDrawInfo->textureU[0][1]);
        REG(0x400048c) = 0x80000;
        REG(0x400048c) = 0;
        REG(0x4000488) = PK(choiceIndicatorDrawInfo->textureV[0][2], choiceIndicatorDrawInfo->textureU[0][2]);
        REG(0x400048c) = 0x80008;
        REG(0x400048c) = 0;
        REG(0x4000488) = PK(choiceIndicatorDrawInfo->textureV[0][3], choiceIndicatorDrawInfo->textureU[0][3]);
        REG(0x400048c) = 8;
        REG(0x400048c) = 0;
    }
    REG(0x4000448) = 1;
    visibleRowIndex++;
cj:
    if (visibleRowIndex < listWindow->visibleChoiceRowCount) goto bj;
out:
    REG(0x4000504) = 0;
    if (listWindow->scrollbarEnabled != 0) {
        UiScrollbar_InitDrawInfo(&scrollbarDrawInfo, listWindow);
        scrollbarDrawInfo.drawX = listWindow->base.width - 0xb;
        scrollbarDrawInfo.drawY = listWindow->scrollbarTopInsetPixels;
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
    REG(0x4000448) = 1;
}
