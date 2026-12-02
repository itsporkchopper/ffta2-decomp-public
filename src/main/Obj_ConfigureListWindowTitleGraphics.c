#include "obj_window.h"
#pragma opt_common_subs off

typedef struct { u16 textureRectX, textureRectY, textureRectWidth, textureRectHeight; } ListTitleTextureRectView;
typedef struct { u8 pad0[6]; u8 textureFormat; u8 pad1[9]; u8 textureWidthSizeCode; u8 textureHeightSizeCode; u16 paletteBankStrideBytes; u8 pad2[0x24]; s32 textureAddress; } ListTitleTextureResourceView;
typedef struct {
    u8 pad0[0x10];
    s32 configuredFrameStyle;
    u8 pad14[0x20 - 0x14];
    s32 primaryTitleSelector;
    s32 secondaryTitleSelector;
    u8 secondaryTitleRowIndex;
} ListTitleConfigurationView;

extern ListTitleTextureResourceView *UiTexture_FindWindowTitle(s32);
extern ListTitleTextureRectView *UiTexture_GetWindowTitleRect(s32);
extern s32 Obj_GetWindowPaletteIndex(void);
extern s32 UiTexture_GetPaletteAddress(ListTitleTextureResourceView *, s32);

s32 Obj_ConfigureListWindowTitleGraphics(ObjListWindow *listWindow, ListTitleConfigurationView *titleConfiguration)
{
    s32 titleMinimumWidthPixels;
    ObjWindowTitle *primaryTitleGraphics;
    ListTitleTextureResourceView *primaryTitleTexture;
    ListTitleTextureRectView *primaryTitleRect;
    s32 primaryTextureXFx12;
    s32 primaryTextureYFx12;
    s32 primaryTitleWidthFx12;
    s32 primaryTitleHeightPixels;
    s32 primaryTitleHeightFx12;
    s32 primaryPaletteIndex;
    ObjWindowTitle *secondaryTitleGraphics;
    ListTitleTextureResourceView *secondaryTitleTexture;
    ListTitleTextureRectView *secondaryTitleRect;
    s32 secondaryTextureXFx12;
    s32 secondaryTextureYFx12;
    s32 secondaryTitleWidthFx12;
    s32 secondaryTitleHeightPixels;
    s32 secondaryTitleHeightFx12;
    s32 primaryPaletteBankStrideBytes;
    s32 secondaryPaletteIndex;
    s32 secondaryPaletteBankStrideBytes;
    listWindow->base.titles[0].titleSelector = titleConfiguration->primaryTitleSelector;
    listWindow->base.titles[1].titleSelector = titleConfiguration->secondaryTitleSelector;
    listWindow->base.titles[1].rowIndex = titleConfiguration->secondaryTitleRowIndex;
    titleMinimumWidthPixels = 0;
    if (listWindow->base.titles[0].titleSelector != 0) {
        primaryTitleGraphics = &listWindow->base.titles[0];
        primaryTitleTexture = UiTexture_FindWindowTitle(listWindow->base.titles[0].titleSelector);
        primaryTitleRect = UiTexture_GetWindowTitleRect(listWindow->base.titles[0].titleSelector);
        primaryTextureXFx12 = (primaryTitleRect ? primaryTitleRect->textureRectX : 0) << 12;
        primaryTextureYFx12 = (primaryTitleRect ? primaryTitleRect->textureRectY : 0) << 12;
        primaryTitleWidthFx12 = (primaryTitleRect ? primaryTitleRect->textureRectWidth : 0) << 12;
        primaryTitleHeightPixels = primaryTitleRect ? primaryTitleRect->textureRectHeight : 0;
        primaryTitleHeightFx12 = primaryTitleHeightPixels << 12;
        primaryTitleGraphics->textureFormat = primaryTitleTexture->textureFormat;
        primaryTitleGraphics->textureWidthSizeCode = primaryTitleTexture->textureWidthSizeCode;
        primaryTitleGraphics->textureHeightSizeCode = primaryTitleTexture->textureHeightSizeCode;
        primaryTitleGraphics->textureAddress = primaryTitleTexture->textureAddress;
        primaryPaletteIndex = Obj_GetWindowPaletteIndex();
        primaryPaletteBankStrideBytes = primaryTitleTexture->paletteBankStrideBytes;
        primaryTitleGraphics->paletteAddress = primaryPaletteIndex * primaryPaletteBankStrideBytes + UiTexture_GetPaletteAddress(primaryTitleTexture, 0);
        primaryTitleGraphics->textureU[0] = primaryTextureXFx12;
        primaryTitleGraphics->textureV[0] = primaryTextureYFx12;
        primaryTitleGraphics->textureU[1] = primaryTextureXFx12;
        primaryTitleGraphics->textureV[1] = primaryTextureYFx12 + (primaryTitleHeightPixels << 12);
        primaryTitleGraphics->textureU[2] = primaryTextureXFx12 + primaryTitleWidthFx12;
        primaryTitleGraphics->textureV[2] = primaryTextureYFx12 + (primaryTitleHeightPixels << 12);
        primaryTitleGraphics->textureU[3] = primaryTextureXFx12 + primaryTitleWidthFx12;
        primaryTitleGraphics->textureV[3] = primaryTextureYFx12;
        if (titleConfiguration->configuredFrameStyle == 0) {
            primaryTitleGraphics->xOffsetPixels = 4;
            primaryTitleGraphics->yOffsetPixels = 2;
        } else if (titleConfiguration->configuredFrameStyle == 1) {
            primaryTitleGraphics->xOffsetPixels = 6;
            primaryTitleGraphics->yOffsetPixels = 2;
        } else if (titleConfiguration->configuredFrameStyle == 2) {
            primaryTitleGraphics->xOffsetPixels = 6;
            primaryTitleGraphics->yOffsetPixels = 2;
        }
        primaryTitleGraphics->depthOffset = 300;
        primaryTitleGraphics->widthFx12 = primaryTitleWidthFx12;
        primaryTitleGraphics->heightFx12 = primaryTitleHeightFx12;
        primaryTitleGraphics->vertexColors[0] = 0x7fff;
        primaryTitleGraphics->vertexColors[1] = 0x7fff;
        primaryTitleGraphics->vertexColors[2] = 0x7fff;
        primaryTitleGraphics->vertexColors[3] = 0x7fff;
        primaryTitleGraphics->polygonAlpha = 0x1f;
        titleMinimumWidthPixels = (primaryTitleRect ? primaryTitleRect->textureRectWidth : 0) + 0xc;
    }
    if (listWindow->base.titles[1].titleSelector != 0) {
        secondaryTitleGraphics = &listWindow->base.titles[1];
        secondaryTitleTexture = UiTexture_FindWindowTitle(listWindow->base.titles[1].titleSelector);
        secondaryTitleRect = UiTexture_GetWindowTitleRect(listWindow->base.titles[1].titleSelector);
        secondaryTextureXFx12 = (secondaryTitleRect ? secondaryTitleRect->textureRectX : 0) << 12;
        secondaryTextureYFx12 = (secondaryTitleRect ? secondaryTitleRect->textureRectY : 0) << 12;
        secondaryTitleWidthFx12 = (secondaryTitleRect ? secondaryTitleRect->textureRectWidth : 0) << 12;
        secondaryTitleHeightPixels = secondaryTitleRect ? secondaryTitleRect->textureRectHeight : 0;
        secondaryTitleHeightFx12 = secondaryTitleHeightPixels << 12;
        secondaryTitleGraphics->textureFormat = secondaryTitleTexture->textureFormat;
        secondaryTitleGraphics->textureWidthSizeCode = secondaryTitleTexture->textureWidthSizeCode;
        secondaryTitleGraphics->textureHeightSizeCode = secondaryTitleTexture->textureHeightSizeCode;
        secondaryTitleGraphics->textureAddress = secondaryTitleTexture->textureAddress;
        secondaryPaletteIndex = Obj_GetWindowPaletteIndex();
        secondaryPaletteBankStrideBytes = secondaryTitleTexture->paletteBankStrideBytes;
        secondaryTitleGraphics->paletteAddress = secondaryPaletteIndex * secondaryPaletteBankStrideBytes + UiTexture_GetPaletteAddress(secondaryTitleTexture, 0);
        secondaryTitleGraphics->textureU[0] = secondaryTextureXFx12;
        secondaryTitleGraphics->textureV[0] = secondaryTextureYFx12;
        secondaryTitleGraphics->textureU[1] = secondaryTextureXFx12;
        secondaryTitleGraphics->textureV[1] = secondaryTextureYFx12 + (secondaryTitleHeightPixels << 12);
        secondaryTitleGraphics->textureU[2] = secondaryTextureXFx12 + secondaryTitleWidthFx12;
        secondaryTitleGraphics->textureV[2] = secondaryTextureYFx12 + (secondaryTitleHeightPixels << 12);
        secondaryTitleGraphics->textureU[3] = secondaryTextureXFx12 + secondaryTitleWidthFx12;
        secondaryTitleGraphics->textureV[3] = secondaryTextureYFx12;
        if (titleConfiguration->configuredFrameStyle == 0) {
            secondaryTitleGraphics->xOffsetPixels = 4;
            secondaryTitleGraphics->yOffsetPixels = (secondaryTitleGraphics->rowIndex << 4) + 0x10;
        } else if (titleConfiguration->configuredFrameStyle == 1) {
            secondaryTitleGraphics->xOffsetPixels = 6;
            secondaryTitleGraphics->yOffsetPixels = (secondaryTitleGraphics->rowIndex << 4) + 0xf;
        } else if (titleConfiguration->configuredFrameStyle == 2) {
            secondaryTitleGraphics->xOffsetPixels = 6;
            secondaryTitleGraphics->yOffsetPixels = (secondaryTitleGraphics->rowIndex << 4) + 0xf;
        }
        secondaryTitleGraphics->depthOffset = 300;
        secondaryTitleGraphics->widthFx12 = secondaryTitleWidthFx12;
        secondaryTitleGraphics->heightFx12 = secondaryTitleHeightFx12;
        secondaryTitleGraphics->vertexColors[0] = 0x7fff;
        secondaryTitleGraphics->vertexColors[1] = 0x7fff;
        secondaryTitleGraphics->vertexColors[2] = 0x7fff;
        secondaryTitleGraphics->vertexColors[3] = 0x7fff;
        secondaryTitleGraphics->polygonAlpha = 0x1f;
        if ((secondaryTitleRect ? secondaryTitleRect->textureRectWidth : 0) + 0xc > titleMinimumWidthPixels) titleMinimumWidthPixels = (secondaryTitleRect ? secondaryTitleRect->textureRectWidth : 0) + 0xc;
    }
    return titleMinimumWidthPixels;
}
