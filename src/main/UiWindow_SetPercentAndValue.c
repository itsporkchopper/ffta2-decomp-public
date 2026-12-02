#include "ui_object.h"

typedef struct PercentValueWindowPrefixView {
    UiObj base;
    u8 unk_7c[0x1];
    u8 percentInput;
    u16 valueInputBits;
    s16 minusSignXGap;
} PercentValueWindowPrefixView;

extern struct { s32 pad[8]; PercentValueWindowPrefixView *percentValueWindow; } gUiWindows;
extern void *UiElement_FindById(void *elementStorage, s32 elementId);
extern void UiNumber_SetValue(UiCallbackElement *numberElement, s32 formatFlags, s32 value);
extern void UiImage_SetTextureRectIndex(UiImageElement *imageElement, s32 textureRectIndex);
extern void UiObj_ShowTree(PercentValueWindowPrefixView *window);
extern u8 *UiTexture_GetRect(void *texture, s32 rectangleIndex);

#pragma opt_lifetimes off
void UiWindow_SetPercentAndValue(u8 percentInput, s32 valueInput)
{
    UiImageElement *digitElements[3];
    s32 digitIndex;
    s32 negativeValue;
    s32 x;
    s32 displayPercent;
    UiImageElement *imageElement;

    negativeValue = 0;
    if (gUiWindows.percentValueWindow == 0) return;
    gUiWindows.percentValueWindow->percentInput = percentInput;
    gUiWindows.percentValueWindow->valueInputBits = valueInput;
    if (percentInput == 0xff) {
        digitElements[0] = UiElement_FindById(&gUiWindows.percentValueWindow->base.elementStorage, 7);
        digitElements[1] = UiElement_FindById(&gUiWindows.percentValueWindow->base.elementStorage, 8);
        digitElements[2] = UiElement_FindById(&gUiWindows.percentValueWindow->base.elementStorage, 9);
        digitIndex = 0;
        goto c0;
b0:
        digitElements[digitIndex]->header.visible = 1;
        UiImage_SetTextureRectIndex(digitElements[digitIndex], 0xd);
        digitIndex++;
c0:
        if (digitIndex < 3) goto b0;
        displayPercent = 0;
    } else {
        if (percentInput > 100) displayPercent = 100;
        else displayPercent = gUiWindows.percentValueWindow->percentInput;
        UiNumber_SetValue(UiElement_FindById(&gUiWindows.percentValueWindow->base.elementStorage, 6), 0, displayPercent);
    }
    imageElement = UiElement_FindById(&gUiWindows.percentValueWindow->base.elementStorage, 3);
    if (displayPercent == 0) {
        imageElement->header.visible = 0;
    } else {
        imageElement->header.visible = 1;
        x = (imageElement->header.descriptor->width * displayPercent) / 100;
        if (x == 0 && displayPercent > 0) x = 1;
        imageElement->header.width = x;
        *(s16 *)(UiTexture_GetRect(imageElement->texture, imageElement->rectIndex) + 4) = x;
    }
    digitElements[0] = UiElement_FindById(&gUiWindows.percentValueWindow->base.elementStorage, 0xb);
    digitElements[1] = UiElement_FindById(&gUiWindows.percentValueWindow->base.elementStorage, 0xc);
    digitElements[2] = UiElement_FindById(&gUiWindows.percentValueWindow->base.elementStorage, 0xd);
    if (valueInput == 10000) {
        digitIndex = 0;
        goto c1;
b1:
        digitElements[digitIndex]->header.visible = 1;
        UiImage_SetTextureRectIndex(digitElements[digitIndex], 0xd);
        digitIndex++;
c1:
        if (digitIndex < 3) goto b1;
    } else if (valueInput == 10001) {
        digitIndex = 0;
        goto c2;
b2:
        digitElements[digitIndex]->header.visible = 1;
        UiImage_SetTextureRectIndex(digitElements[digitIndex], 0xe);
        digitIndex++;
c2:
        if (digitIndex < 3) goto b2;
    } else {
        if (valueInput < 0) negativeValue = 1;
        if (valueInput < 0) valueInput = -valueInput;
        valueInput = (s16)valueInput;
        x = 0x3e7;
        if (x >= valueInput) x = valueInput;
        UiNumber_SetValue(UiElement_FindById(&gUiWindows.percentValueWindow->base.elementStorage, 0xa), 0, x);
    }
    imageElement = UiElement_FindById(&gUiWindows.percentValueWindow->base.elementStorage, 0xe);
    imageElement->header.visible = (negativeValue != 0);
    if (negativeValue != 0) {
        if (valueInput < 10) digitIndex = 2;
        else if (valueInput < 100) digitIndex = 1;
        else digitIndex = 0;
        imageElement->header.x = digitElements[digitIndex]->header.x - gUiWindows.percentValueWindow->minusSignXGap;
    }
    UiObj_ShowTree(gUiWindows.percentValueWindow);
}
