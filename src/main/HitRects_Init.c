#include "types.h"

extern void MI_CpuFill8(void *, s32, s32);

void HitRects_Init(u8 *a)
{
    MI_CpuFill8(a, 0, 0x144);
    a[0x142] = 1;
}
