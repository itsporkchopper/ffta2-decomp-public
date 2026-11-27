
#include "types.h"
typedef struct { s16 a, b, c, d; } T;
s32 Graphics_CalculateDisplayTextureBytes(u8 *h)
{
    s16 i; s32 sum = 0; s32 k;
    T *t;
    switch (h[1]) {
    case 0: k = 0x400; break;
    case 1: k = 0x800; break;
    case 2: k = 0x1000; break;
    case 3: k = 0x1000; break;
    case 4: k = 0x1000; break;
    }
    i = 0; 
    t = (T *)(h + 8);
    goto cond;
body:
    sum += t->c * t->d;
    i++;
    t++;
cond:
    if (i < ((volatile s16 *)h)[3]) goto body;
    return (s32)(((s64)(sum << 12) * k + 0x800) >> 12) >> 12;
}
