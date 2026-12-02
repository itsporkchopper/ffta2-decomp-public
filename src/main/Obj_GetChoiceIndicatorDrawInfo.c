#include "obj_window.h"
#pragma opt_common_subs off
typedef struct { u8 p0[6]; u8 f6; u8 p1[0x12 - 7 - 0]; u16 f12; } H;
extern ObjWindowManager gObjManager;
extern const u8 gObjChoiceIndicatorTextureNameStorage[];
extern u8 *UiTexture_FindByName(const u8 *textureName);
extern s32 Obj_GetWindowPaletteIndex(void);
extern s32 UiTexture_GetPaletteAddress(u8 *texture, s32 paletteIndex);
extern u16 *UiTexture_GetRect(u8 *texture, s32 rectangleIndex);
ObjChoiceIndicatorDrawInfo *Obj_GetChoiceIndicatorDrawInfo(void)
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
    gObjManager.objectList->choiceIndicator.paletteAddress = a * b + UiTexture_GetPaletteAddress(texture, 0);
    if (gObjManager.objectList->choiceIndicatorBuilt == 0) {
        textureRectangles[0] = UiTexture_GetRect(texture, 0);
        textureRectangles[1] = UiTexture_GetRect(texture, 1);
        gObjManager.objectList->choiceIndicator.textureFormat = texture[6];
        gObjManager.objectList->choiceIndicator.textureWidthSizeCode = texture[0x10];
        gObjManager.objectList->choiceIndicator.textureHeightSizeCode = texture[0x11];
        gObjManager.objectList->choiceIndicator.textureAddress = *(u32 *)(texture + 0x38);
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
        gObjManager.objectList->choiceIndicator.textureU[indicatorVariantIndex][0] = a;
        gObjManager.objectList->choiceIndicator.textureV[indicatorVariantIndex][0] = b;
        gObjManager.objectList->choiceIndicator.textureU[indicatorVariantIndex][1] = a;
        gObjManager.objectList->choiceIndicator.textureV[indicatorVariantIndex][1] = hh;
        gObjManager.objectList->choiceIndicator.textureU[indicatorVariantIndex][2] = w;
        gObjManager.objectList->choiceIndicator.textureV[indicatorVariantIndex][2] = hh;
        gObjManager.objectList->choiceIndicator.textureU[indicatorVariantIndex][3] = w;
        gObjManager.objectList->choiceIndicator.textureV[indicatorVariantIndex][3] = b;
        indicatorVariantIndex++;
    cond:
        if (indicatorVariantIndex < 2) goto body;
        gObjManager.objectList->choiceIndicatorBuilt = 1;
    }
    return &gObjManager.objectList->choiceIndicator;
}
