#include "types.h"

typedef struct { u16 h0, h2, h4, h6, h8, ha, hc, he; u8 b10, b11, b12, b13; u16 h14; s16 h16; } D;
extern D gTouch;
extern u32 Touch_GetFlags(void);

s32 Touch_GetPos(u8 *a, u8 *b)
{
    D *d = &gTouch;
    if (d->b10 == 0) return 0;
    if (Touch_GetFlags() == 0) {
        *a = 0;
        *b = 0;
        return 0;
    }
    *a = d->hc;
    *b = d->he;
    return 1;
}
