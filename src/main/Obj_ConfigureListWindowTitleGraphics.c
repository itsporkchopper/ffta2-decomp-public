#include "types.h"
#pragma opt_common_subs off

typedef struct { u16 textureRectX, textureRectY, textureRectWidth, textureRectHeight; } ListTitleTextureRectView;
typedef struct { u8 pad0[6]; u8 textureFormat; u8 pad1[9]; u8 textureWidthSizeCode; u8 textureHeightSizeCode; u16 paletteBankStrideBytes; u8 pad2[0x24]; s32 textureAddress; } ListTitleTextureResourceView;
typedef struct {
    u8 pad0[4];
    s16 drawOffsetX, drawOffsetY;
    s32 depthOffset;
    s32 wc;
    s32 drawWidthFx12;
    s32 drawHeightFx12;
    s16 vertex0Color, vertex1Color, vertex2Color, vertex3Color;
    u8 alpha;
    u8 pad21[3];
    s32 textureFormat;
    s32 textureWidthSizeCode;
    s32 textureHeightSizeCode;
    s32 textureAddress;
    s32 paletteAddress;
    s32 vertex0TextureUFx12;
    s32 vertex1TextureUFx12;
    s32 vertex2TextureUFx12;
    s32 vertex3TextureUFx12;
    s32 vertex0TextureVFx12;
    s32 vertex1TextureVFx12;
    s32 vertex2TextureVFx12;
    s32 vertex3TextureVFx12;
    u8 b58;
} ListTitleGraphicsView;
typedef struct {
    u8 pad0[0x1b0];
    s32 primaryTitleSelector;
    u8 pad1b4[0x20c - 0x1b4];
    s32 secondaryTitleSelector;
    u8 pad210[0x264 - 0x210];
    u8 secondaryTitleRowIndex;
} ListTitleWindowView;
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

s32 Obj_ConfigureListWindowTitleGraphics(ListTitleWindowView *listWindow, ListTitleConfigurationView *titleConfiguration)
{
    s32 titleMinimumWidthPixels;
    ListTitleGraphicsView *primaryTitleGraphics;
    ListTitleTextureResourceView *primaryTitleTexture;
    ListTitleTextureRectView *primaryTitleRect;
    s32 primaryTextureXFx12;
    s32 primaryTextureYFx12;
    s32 primaryTitleWidthFx12;
    s32 primaryTitleHeightPixels;
    s32 primaryTitleHeightFx12;
    s32 primaryPaletteIndex;
    ListTitleGraphicsView *secondaryTitleGraphics;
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
    listWindow->primaryTitleSelector = titleConfiguration->primaryTitleSelector;
    listWindow->secondaryTitleSelector = titleConfiguration->secondaryTitleSelector;
    listWindow->secondaryTitleRowIndex = titleConfiguration->secondaryTitleRowIndex;
    titleMinimumWidthPixels = 0;
    if (listWindow->primaryTitleSelector != 0) {
        primaryTitleGraphics = (ListTitleGraphicsView *)((u8 *)listWindow + 0x1b0);
        primaryTitleTexture = UiTexture_FindWindowTitle(listWindow->primaryTitleSelector);
        primaryTitleRect = UiTexture_GetWindowTitleRect(listWindow->primaryTitleSelector);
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
        primaryTitleGraphics->vertex0TextureUFx12 = primaryTextureXFx12;
        primaryTitleGraphics->vertex0TextureVFx12 = primaryTextureYFx12;
        primaryTitleGraphics->vertex1TextureUFx12 = primaryTextureXFx12;
        primaryTitleGraphics->vertex1TextureVFx12 = primaryTextureYFx12 + (primaryTitleHeightPixels << 12);
        primaryTitleGraphics->vertex2TextureUFx12 = primaryTextureXFx12 + primaryTitleWidthFx12;
        primaryTitleGraphics->vertex2TextureVFx12 = primaryTextureYFx12 + (primaryTitleHeightPixels << 12);
        primaryTitleGraphics->vertex3TextureUFx12 = primaryTextureXFx12 + primaryTitleWidthFx12;
        primaryTitleGraphics->vertex3TextureVFx12 = primaryTextureYFx12;
        if (titleConfiguration->configuredFrameStyle == 0) {
            primaryTitleGraphics->drawOffsetX = 4;
            primaryTitleGraphics->drawOffsetY = 2;
        } else if (titleConfiguration->configuredFrameStyle == 1) {
            primaryTitleGraphics->drawOffsetX = 6;
            primaryTitleGraphics->drawOffsetY = 2;
        } else if (titleConfiguration->configuredFrameStyle == 2) {
            primaryTitleGraphics->drawOffsetX = 6;
            primaryTitleGraphics->drawOffsetY = 2;
        }
        primaryTitleGraphics->depthOffset = 300;
        primaryTitleGraphics->drawWidthFx12 = primaryTitleWidthFx12;
        primaryTitleGraphics->drawHeightFx12 = primaryTitleHeightFx12;
        primaryTitleGraphics->vertex0Color = 0x7fff;
        primaryTitleGraphics->vertex1Color = 0x7fff;
        primaryTitleGraphics->vertex2Color = 0x7fff;
        primaryTitleGraphics->vertex3Color = 0x7fff;
        primaryTitleGraphics->alpha = 0x1f;
        titleMinimumWidthPixels = (primaryTitleRect ? primaryTitleRect->textureRectWidth : 0) + 0xc;
    }
    if (listWindow->secondaryTitleSelector != 0) {
        secondaryTitleGraphics = (ListTitleGraphicsView *)((u8 *)listWindow + 0x20c);
        secondaryTitleTexture = UiTexture_FindWindowTitle(listWindow->secondaryTitleSelector);
        secondaryTitleRect = UiTexture_GetWindowTitleRect(listWindow->secondaryTitleSelector);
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
        secondaryTitleGraphics->vertex0TextureUFx12 = secondaryTextureXFx12;
        secondaryTitleGraphics->vertex0TextureVFx12 = secondaryTextureYFx12;
        secondaryTitleGraphics->vertex1TextureUFx12 = secondaryTextureXFx12;
        secondaryTitleGraphics->vertex1TextureVFx12 = secondaryTextureYFx12 + (secondaryTitleHeightPixels << 12);
        secondaryTitleGraphics->vertex2TextureUFx12 = secondaryTextureXFx12 + secondaryTitleWidthFx12;
        secondaryTitleGraphics->vertex2TextureVFx12 = secondaryTextureYFx12 + (secondaryTitleHeightPixels << 12);
        secondaryTitleGraphics->vertex3TextureUFx12 = secondaryTextureXFx12 + secondaryTitleWidthFx12;
        secondaryTitleGraphics->vertex3TextureVFx12 = secondaryTextureYFx12;
        if (titleConfiguration->configuredFrameStyle == 0) {
            secondaryTitleGraphics->drawOffsetX = 4;
            secondaryTitleGraphics->drawOffsetY = (secondaryTitleGraphics->b58 << 4) + 0x10;
        } else if (titleConfiguration->configuredFrameStyle == 1) {
            secondaryTitleGraphics->drawOffsetX = 6;
            secondaryTitleGraphics->drawOffsetY = (secondaryTitleGraphics->b58 << 4) + 0xf;
        } else if (titleConfiguration->configuredFrameStyle == 2) {
            secondaryTitleGraphics->drawOffsetX = 6;
            secondaryTitleGraphics->drawOffsetY = (secondaryTitleGraphics->b58 << 4) + 0xf;
        }
        secondaryTitleGraphics->depthOffset = 300;
        secondaryTitleGraphics->drawWidthFx12 = secondaryTitleWidthFx12;
        secondaryTitleGraphics->drawHeightFx12 = secondaryTitleHeightFx12;
        secondaryTitleGraphics->vertex0Color = 0x7fff;
        secondaryTitleGraphics->vertex1Color = 0x7fff;
        secondaryTitleGraphics->vertex2Color = 0x7fff;
        secondaryTitleGraphics->vertex3Color = 0x7fff;
        secondaryTitleGraphics->alpha = 0x1f;
        if ((secondaryTitleRect ? secondaryTitleRect->textureRectWidth : 0) + 0xc > titleMinimumWidthPixels) titleMinimumWidthPixels = (secondaryTitleRect ? secondaryTitleRect->textureRectWidth : 0) + 0xc;
    }
    return titleMinimumWidthPixels;
}
