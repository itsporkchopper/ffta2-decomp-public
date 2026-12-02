#include "ui_object.h"

typedef struct {
    UiObj base;
    u8 unk_7c[0x2]; u8 firstValue;
} UiNumberPairWindowView;
extern struct { s32 pad[10]; UiNumberPairWindowView *o; } gUiWindows;
extern s32 UiElement_FindById(void *elementStorage, s32 n);
extern void UiNumber_UpdateDigitImages(s32 images, s32 base, s32 fieldWidth, s32 flag, s32 val);

void UiWindow_SetFirstNumberPairValue(u8 value)
{
    s32 digitImages;

    if (gUiWindows.o == 0) return;
    gUiWindows.o->firstValue = value;
    digitImages = UiElement_FindById(&gUiWindows.o->base.elementStorage, 2);
    UiNumber_UpdateDigitImages(digitImages, 3, 1, 0, gUiWindows.o->firstValue);
}
