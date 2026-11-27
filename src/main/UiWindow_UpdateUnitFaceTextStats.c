#include "types.h"

typedef struct {
    u8 pad[8];
    u16 h8[2];
    u16 statGaugeElementId;
    u16 growthStageFirstDigitElementId;
    u16 growthStageTrailingDigitElementIds[1];
    u16 currentPrimaryResourceDigitElementIds[3];
    u16 h18;
    u16 maximumPrimaryResourceDigitElementIds[3];
    u16 currentSecondaryResourceDigitElementIds[3];
    u16 h26;
    u16 maximumSecondaryResourceDigitElementIds[3];
    u16 unitStateIconElementId;
    u16 messageTextElementId;
} T;

typedef struct {
    u32 f0, f4;
    u32 f8_0 : 22;
    u32 enabled : 1;
    u32 f8_r : 9;
    u8 pad_c[0x14 - 0xc];
    u32 textureAddress;
    u8 pad_18[2];
    u8 textureRectIndex;
} P;

typedef struct {
    u8 pad[0x24];
    u8 f24[0x5c];
    s32 unit;
    u8 pad84;
    u8 layoutVariant;
    u8 pad86[0x90 - 0x86];
    u16 gaugeOriginalScreenY;
    u16 pad92;
    u16 gaugeOriginalTextureY;
    u16 gaugeFullHeight;
    s32 a0 : 1;
    s32 a1 : 1;
    s32 a2 : 1;
    s32 a3 : 1;
    s32 a4 : 1;
    s32 a5 : 1;
    s32 a6 : 1;
    s32 rest : 25;
} O;

extern T gUiWindowUnitFaceTextVariantElementIds[];

extern u32 Unit_GetProperty(s32 h, s32 i);
extern P *UiElement_FindById(void *p, s32 v);
extern void UiImage_SetPaletteIndex(P *p, s32 v);
extern void UiImage_SetTextureRectIndex(P *p, s32 v);
extern void UiText_SetPaletteIndex(P *p, u8 v);
extern void UiNumber_UpdateDigitImages(P *p, s32 a, s32 b, s32 c, s32 d);
extern u32 BattleSlot_GetProperty(u32 h, s32 v);
extern u16 *UiTexture_GetRect(u32 a, u8 b);

static inline BOOL fl(s32 h, u32 m)
{
    return (Unit_GetProperty(h, 8) & m) != 0;
}

#pragma opt_lifetimes off
static inline void set458(P *p, O *o)
{
    UiText_SetPaletteIndex(p, o->a0 != 0 ? 0xd : 0);
}

#pragma opt_lifetimes off
void UiWindow_UpdateUnitFaceTextStats(O *window)
{
    P *element;
    u32 r5;
    s32 i;
    s32 n;
    T *variantElementIds;
    s32 imagePaletteIndex;
    u16 *gaugeTextureRect;

    if (window->unit == 0) {
        return;
    }
    window->a0 = 0;
    if (fl(window->unit, 1)) {
        window->a0 = 1;
    }
    window->a1 = 0;
    if (fl(window->unit, 4)) {
        window->a1 = 1;
    }
    window->a2 = 0;
    if (window->a0 != 0) {
        if (fl(window->unit, 2)) {
            window->a2 = 1;
        }
    }
    variantElementIds = &gUiWindowUnitFaceTextVariantElementIds[window->layoutVariant];
    if (window->a0 != 0) {
        imagePaletteIndex = 3;
    } else {
        imagePaletteIndex = 0;
    }
    i = 0;
    goto c1;
b1:
    UiImage_SetPaletteIndex(UiElement_FindById(window->f24, variantElementIds->h8[i]), imagePaletteIndex);
    i++;
c1:
    if (i < 2) goto b1;
    set458(UiElement_FindById(window->f24, variantElementIds->messageTextElementId), window);
    if (window->a0 != 0) {
        imagePaletteIndex = 1;
    } else {
        imagePaletteIndex = 0;
    }
    i = 0;
    goto c2;
b2:
    UiImage_SetPaletteIndex(UiElement_FindById(window->f24, ((u16 *)variantElementIds)[7 + i]), imagePaletteIndex);
    i++;
c2:
    if (i < 2) goto b2;
    element = UiElement_FindById(window->f24, variantElementIds->growthStageFirstDigitElementId);
    UiNumber_UpdateDigitImages(element, 0, 2, 0, Unit_GetProperty(window->unit, 0xe));
    n = Unit_GetProperty(window->unit, 0x1d);
    i = 0;
    goto c3;
b3:
    r5 = (u32)UiElement_FindById(window->f24, variantElementIds->currentPrimaryResourceDigitElementIds[i]);
    UiImage_SetPaletteIndex((P *)r5, imagePaletteIndex);
    if (n > 0x3e7) {
        UiImage_SetTextureRectIndex((P *)r5, 10);
        ((P *)r5)->enabled = 1;
    }
    i++;
c3:
    if (i < 3) goto b3;
    if (n <= 0x3e7) {
        element = UiElement_FindById(window->f24, variantElementIds->currentPrimaryResourceDigitElementIds[0]);
        UiNumber_UpdateDigitImages(element, 0, 3, 0, n);
    }
    UiImage_SetPaletteIndex(UiElement_FindById(window->f24, variantElementIds->h18), imagePaletteIndex);
    n = Unit_GetProperty(window->unit, 0x1e);
    i = 0;
    goto c4;
b4:
    r5 = (u32)UiElement_FindById(window->f24, variantElementIds->maximumPrimaryResourceDigitElementIds[i]);
    UiImage_SetPaletteIndex((P *)r5, imagePaletteIndex);
    if (n > 0x3e7) {
        UiImage_SetTextureRectIndex((P *)r5, 0x16);
        ((P *)r5)->enabled = 1;
    }
    i++;
c4:
    if (i < 3) goto b4;
    if (n <= 0x3e7) {
        element = UiElement_FindById(window->f24, variantElementIds->maximumPrimaryResourceDigitElementIds[0]);
        UiNumber_UpdateDigitImages(element, 0xc, 3, 0, n);
    }
    i = 0;
    goto c5;
b5:
    UiImage_SetPaletteIndex(UiElement_FindById(window->f24, variantElementIds->currentSecondaryResourceDigitElementIds[i]), imagePaletteIndex);
    i++;
c5:
    if (i < 3) goto b5;
    element = UiElement_FindById(window->f24, variantElementIds->currentSecondaryResourceDigitElementIds[0]);
    UiNumber_UpdateDigitImages(element, 0, 3, 0, Unit_GetProperty(window->unit, 0x1f));
    UiImage_SetPaletteIndex(UiElement_FindById(window->f24, variantElementIds->h26), imagePaletteIndex);
    i = 0;
    goto c6;
b6:
    UiImage_SetPaletteIndex(UiElement_FindById(window->f24, variantElementIds->maximumSecondaryResourceDigitElementIds[i]), imagePaletteIndex);
    i++;
c6:
    if (i < 3) goto b6;
    element = UiElement_FindById(window->f24, variantElementIds->maximumSecondaryResourceDigitElementIds[0]);
    UiNumber_UpdateDigitImages(element, 0xc, 3, 0, Unit_GetProperty(window->unit, 0x20));
    if (window->layoutVariant == 1) {
        u32 optionalImagesEnabled;
        if (window->a3 != 0) {
            optionalImagesEnabled = 1;
        } else {
            optionalImagesEnabled = 0;
        }
        element = UiElement_FindById(window->f24, 0x20);
        element->enabled = optionalImagesEnabled;
        element = UiElement_FindById(window->f24, 0x21);
        element->enabled = optionalImagesEnabled;
    }
    element = UiElement_FindById(window->f24, variantElementIds->unitStateIconElementId);
    r5 = 1;
    if (window->a1 != 0) {
        UiImage_SetTextureRectIndex(element, 0x1d);
    } else if (window->a2 != 0) {
        UiImage_SetTextureRectIndex(element, 0x1c);
    } else {
        r5 = 0;
    }
    element->enabled = r5;
    n = Unit_GetProperty(window->unit, 1);
    if (n == 0) {
        r5 = 0;
    } else {
        r5 = BattleSlot_GetProperty(n, 0x35);
    }
    element = UiElement_FindById(window->f24, variantElementIds->statGaugeElementId);
    gaugeTextureRect = UiTexture_GetRect(element->textureAddress, element->textureRectIndex);
    {
        u32 fullGaugeHeight = window->gaugeFullHeight;
        u16 visibleGaugeHeight;
        u32 croppedGaugeHeight;
        i = (fullGaugeHeight * r5) / 100;
        if (i == 0) {
            if (r5 != 0) {
                i = 1;
            }
        }
        croppedGaugeHeight = fullGaugeHeight - i;
        visibleGaugeHeight = i;
        *(u16 *)((u8 *)element + 0xe) = window->gaugeOriginalScreenY + croppedGaugeHeight;
        *(u16 *)((u8 *)element + 0x12) = visibleGaugeHeight;
        gaugeTextureRect[1] = window->gaugeOriginalTextureY + croppedGaugeHeight;
        gaugeTextureRect[3] = visibleGaugeHeight;
    }
}
