#include "types.h"

typedef struct { u16 h0, h2, h4, h6, h8, ha, hc, he; u8 b10, b11, b12, b13; u16 h14; s16 h16; } D;
extern D gTouch;

void Touch_SetFlags(s32 v)
{
    
    if (gTouch.b10 == 0) return;
    gTouch.h14 = v;
    if (v == 0) gTouch.b13 = 1;
}
