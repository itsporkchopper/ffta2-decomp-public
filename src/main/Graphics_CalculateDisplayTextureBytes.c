
#include "types.h"
typedef struct { s16 a, b, c, d; } T;
s32 Graphics_CalculateDisplayTextureBytes(u8 *displayResourceEntry)
{
    s16 i; s32 areaSum = 0; s32 k;
    T *rect;
    switch (displayResourceEntry[1]) {
    case 0: k = 0x400; break;
    case 1: k = 0x800; break;
    case 2: k = 0x1000; break;
    case 3: k = 0x1000; break;
    case 4: k = 0x1000; break;
    }
    i = 0; 
    rect = (T *)(displayResourceEntry + 8);
    goto cond;
body:
    areaSum += rect->c * rect->d;
    i++;
    rect++;
cond:
    if (i < ((volatile s16 *)displayResourceEntry)[3]) goto body;
    return (s32)(((s64)(areaSum << 12) * k + 0x800) >> 12) >> 12;
}
