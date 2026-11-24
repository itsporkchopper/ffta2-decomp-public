#include "types.h"

typedef struct { u16 h0, h2, h4, h6, h8, ha, hc, he; u8 b10, b11, b12, b13; u16 h14; s16 h16; } D;
extern D gTouch;
extern s32 Pad_GetHeld(void);

u32 Touch_GetFlags(void)
{
    if (gTouch.b10 == 0) return 0;
    if (Pad_GetHeld() != 0) return 0;
    return gTouch.h14;
}
