#include "types.h"
extern const u16 gUiWindowNumericImageColorElementIds[];
extern u8 **UiElement_FindById(void *, u32);
extern void UiImage_SetColorIndices(void *, u32, u32, u32);
#pragma opt_lifetimes off
void UiWindow_ApplyNumericWindowImageColors(u8 *o, s32 a, s32 b, u32 c) {
    u32 y, x, i;
    x = a;
    y = b;
    i = 0;
    x &= 0xff;
    y &= 0xff;
    goto cond;
body:
    {
        u8 **q = UiElement_FindById(o + 0x24, gUiWindowNumericImageColorElementIds[i]);
        u8 *p = *q;
        u32 s, t;
        if (a == -1) s = p[0x10]; else s = x;
        if (b == -1) t = p[0x11]; else t = y;
        UiImage_SetColorIndices(q, s, t, c);
        i++;
    }
cond:
    if (i < 8) goto body;
}
