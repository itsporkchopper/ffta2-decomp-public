#include "types.h"

typedef struct { u8 pad[0x24]; u8 sub[0x5a]; u8 f7e; } O;
extern struct { s32 pad[10]; O *o; } gUiWindows;
extern s32 UiElement_FindById(void *p, s32 n);
extern void UiNumber_UpdateDigitImages(s32 a, s32 b, s32 c, s32 d, s32 e);

void UiWindow_SetFirstNumberPairValue(u8 v)
{
    s32 h;

    if (gUiWindows.o == 0) return;
    gUiWindows.o->f7e = v;
    h = UiElement_FindById(gUiWindows.o->pad + 0x24, 2);
    UiNumber_UpdateDigitImages(h, 3, 1, 0, gUiWindows.o->f7e);
}
