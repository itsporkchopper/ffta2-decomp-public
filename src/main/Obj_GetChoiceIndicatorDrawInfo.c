#include "types.h"
#pragma opt_common_subs off
typedef struct { u32 vertex0Fx12, vertex1Fx12, vertex2Fx12, vertex3Fx12; } ChoiceIndicatorUvAxisQuadView;
typedef struct {
    u8 p0[0xc];
    u32 textureFormat, textureWidthSizeCode, textureHeightSizeCode, textureAddress, paletteAddress;
    ChoiceIndicatorUvAxisQuadView textureUByVariant[2];
    ChoiceIndicatorUvAxisQuadView textureVByVariant[2];
    u8 p1[0x60 - 0x60];
    u32 drawInfoInitialized : 1;
} ChoiceIndicatorObjectListPrefixView;
typedef struct { u32 f0; ChoiceIndicatorObjectListPrefixView *objectList; void *cur; } ChoiceIndicatorManagerPrefixView;
typedef struct { u8 p0[6]; u8 f6; u8 p1[0x12 - 7 - 0]; u16 f12; } H;
extern ChoiceIndicatorManagerPrefixView gObjManager;
extern const u8 gObjChoiceIndicatorTextureNameStorage[];
extern u8 *UiTexture_FindByName(const u8 *textureName);
extern s32 Obj_GetWindowPaletteIndex(void);
extern s32 UiTexture_GetPaletteAddress(u8 *texture, s32 paletteIndex);
extern u16 *UiTexture_GetRect(u8 *texture, s32 rectangleIndex);
u8 *Obj_GetChoiceIndicatorDrawInfo(void)
{
    u8 *texture;
    s32 a;
    u32 b;
    u16 *textureRectangles[2];
    s32 indicatorVariantIndex;
    u16 *textureRect;
    s32 w;
    s32 hh;
    texture = UiTexture_FindByName(gObjChoiceIndicatorTextureNameStorage);
    a = Obj_GetWindowPaletteIndex();
    b = *(u16 *)(texture + 0x12);
    gObjManager.objectList->paletteAddress = a * b + UiTexture_GetPaletteAddress(texture, 0);
    if (gObjManager.objectList->drawInfoInitialized == 0) {
        textureRectangles[0] = UiTexture_GetRect(texture, 0);
        textureRectangles[1] = UiTexture_GetRect(texture, 1);
        gObjManager.objectList->textureFormat = texture[6];
        gObjManager.objectList->textureWidthSizeCode = texture[0x10];
        gObjManager.objectList->textureHeightSizeCode = texture[0x11];
        gObjManager.objectList->textureAddress = *(u32 *)(texture + 0x38);
        indicatorVariantIndex = 0;
        goto cond;
    body:
        textureRect = textureRectangles[indicatorVariantIndex];
        a = (textureRect ? textureRect[0] : 0) << 12;
        b = (textureRect ? textureRect[1] : 0) << 12;
        w = textureRect ? textureRect[2] : 0;
        hh = textureRect ? textureRect[3] : 0;
        hh = b + (hh << 12);
        w = a + (w << 12);
        gObjManager.objectList->textureUByVariant[indicatorVariantIndex].vertex0Fx12 = a;
        gObjManager.objectList->textureVByVariant[indicatorVariantIndex].vertex0Fx12 = b;
        gObjManager.objectList->textureUByVariant[indicatorVariantIndex].vertex1Fx12 = a;
        gObjManager.objectList->textureVByVariant[indicatorVariantIndex].vertex1Fx12 = hh;
        gObjManager.objectList->textureUByVariant[indicatorVariantIndex].vertex2Fx12 = w;
        gObjManager.objectList->textureVByVariant[indicatorVariantIndex].vertex2Fx12 = hh;
        gObjManager.objectList->textureUByVariant[indicatorVariantIndex].vertex3Fx12 = w;
        gObjManager.objectList->textureVByVariant[indicatorVariantIndex].vertex3Fx12 = b;
        indicatorVariantIndex++;
    cond:
        if (indicatorVariantIndex < 2) goto body;
        gObjManager.objectList->drawInfoInitialized = 1;
    }
    return (u8 *)gObjManager.objectList + 0xc;
}
