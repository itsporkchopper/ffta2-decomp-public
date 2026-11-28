#include "types.h"

typedef struct PercentValueElementPrefixView {
    u8 *descriptor;
    u32 f4;
    u32 pad8 : 22;
    u32 enabled : 1;
    u32 pad8b : 9;
    s16 positionX;
    s16 h0e;
    s16 width;
    s16 h12;
    void *f14;
    u8 f18, f19, f1a;
} PercentValueElementPrefixView;

typedef struct PercentValueWindowPrefixView {
    u8 pad[0x24];
    u8 sub[0x59];
    u8 percentInput;
    u16 valueInputBits;
    s16 minusSignXGap;
} PercentValueWindowPrefixView;

extern struct { s32 pad[8]; PercentValueWindowPrefixView *o; } gUiWindows;
extern PercentValueElementPrefixView *UiElement_FindById(void *elementStorage, s32 elementId);
extern void UiNumber_SetValue(PercentValueElementPrefixView *numberElement, s32 formatFlags, s32 value);
extern void UiImage_SetTextureRectIndex(PercentValueElementPrefixView *imageElement, s32 textureRectIndex);
extern void UiObj_ShowTree(PercentValueWindowPrefixView *window);
extern u8 *UiTexture_GetRect(void *texture, s32 rectangleIndex);

#pragma opt_lifetimes off
void UiWindow_SetPercentAndValue(u8 percentInput, s32 valueInput)
{
    PercentValueElementPrefixView *digitElements[3];
    s32 digitIndex;
    s32 negativeValue;
    s32 x;
    s32 displayPercent;
    PercentValueElementPrefixView *imageElement;

    negativeValue = 0;
    if (gUiWindows.o == 0) return;
    gUiWindows.o->percentInput = percentInput;
    gUiWindows.o->valueInputBits = valueInput;
    if (percentInput == 0xff) {
        digitElements[0] = UiElement_FindById(gUiWindows.o->sub, 7);
        digitElements[1] = UiElement_FindById(gUiWindows.o->sub, 8);
        digitElements[2] = UiElement_FindById(gUiWindows.o->sub, 9);
        digitIndex = 0;
        goto c0;
b0:
        digitElements[digitIndex]->enabled = 1;
        UiImage_SetTextureRectIndex(digitElements[digitIndex], 0xd);
        digitIndex++;
c0:
        if (digitIndex < 3) goto b0;
        displayPercent = 0;
    } else {
        if (percentInput > 100) displayPercent = 100;
        else displayPercent = gUiWindows.o->percentInput;
        UiNumber_SetValue(UiElement_FindById(gUiWindows.o->sub, 6), 0, displayPercent);
    }
    imageElement = UiElement_FindById(gUiWindows.o->sub, 3);
    if (displayPercent == 0) {
        imageElement->enabled = 0;
    } else {
        imageElement->enabled = 1;
        x = (*(s16 *)(imageElement->descriptor + 0xc) * displayPercent) / 100;
        if (x == 0 && displayPercent > 0) x = 1;
        imageElement->width = x;
        *(s16 *)(UiTexture_GetRect(imageElement->f14, imageElement->f1a) + 4) = x;
    }
    digitElements[0] = UiElement_FindById(gUiWindows.o->sub, 0xb);
    digitElements[1] = UiElement_FindById(gUiWindows.o->sub, 0xc);
    digitElements[2] = UiElement_FindById(gUiWindows.o->sub, 0xd);
    if (valueInput == 10000) {
        digitIndex = 0;
        goto c1;
b1:
        digitElements[digitIndex]->enabled = 1;
        UiImage_SetTextureRectIndex(digitElements[digitIndex], 0xd);
        digitIndex++;
c1:
        if (digitIndex < 3) goto b1;
    } else if (valueInput == 10001) {
        digitIndex = 0;
        goto c2;
b2:
        digitElements[digitIndex]->enabled = 1;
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
        UiNumber_SetValue(UiElement_FindById(gUiWindows.o->sub, 0xa), 0, x);
    }
    imageElement = UiElement_FindById(gUiWindows.o->sub, 0xe);
    imageElement->enabled = (negativeValue != 0);
    if (negativeValue != 0) {
        if (valueInput < 10) digitIndex = 2;
        else if (valueInput < 100) digitIndex = 1;
        else digitIndex = 0;
        imageElement->positionX = digitElements[digitIndex]->positionX - gUiWindows.o->minusSignXGap;
    }
    UiObj_ShowTree(gUiWindows.o);
}
