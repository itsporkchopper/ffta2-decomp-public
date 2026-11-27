#include "types.h"
typedef struct { u8 pad[8]; u32 off; u32 n; } H;
void *Graphics_GetDisplayResourceEntry(u8 *h, u32 i)
{
    u8 *t;
    if (((u32 *)h)[3] <= i) return 0;
    t = h + ((u32 *)h)[2];
    return t + *(u16 *)(t + i * 2);
}
