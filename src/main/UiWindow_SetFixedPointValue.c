#pragma opt_propagation off
#pragma opt_lifetimes off
#include "types.h"
typedef struct { u8 pad[0x24]; u8 sub[0x5a]; s16 f7e; } P;
typedef struct { u32 pad[6]; P *f18; } G;
extern G gUiWindows;
extern void *UiElement_FindById(void *, u32);
extern void UiNumber_UpdateDigitImages(void *, u32, u32, u32, s32);
void UiWindow_SetFixedPointValue(s32 a)
{
    s32 r5;
    if (gUiWindows.f18 == 0) return;
    gUiWindows.f18->f7e = a;
    if (a < 0) a = 0;
    r5 = a / 16;
    if (r5 > 99) r5 = 99;
    UiNumber_UpdateDigitImages(UiElement_FindById(gUiWindows.f18->sub, 2), 3, 2, 0, r5);
    r5 = (a % 16 * 10) / 16;
    UiNumber_UpdateDigitImages(UiElement_FindById(gUiWindows.f18->sub, 5), 3, 1, 0, r5);
}
