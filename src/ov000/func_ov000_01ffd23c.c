#include "types.h"
extern void MI_CpuCopy8(void *a, void *b, u32 n);
extern void MTX_Concat44(void *a, void *b, void *c);
extern u8 gCurrentTransformMatrix[];
extern u8 data_027e12e8[];
void func_ov000_01ffd23c(void *a)
{
    MI_CpuCopy8(a, gCurrentTransformMatrix, 0x40);
    MTX_Concat44(gCurrentTransformMatrix, data_027e12e8, gCurrentTransformMatrix);
}
