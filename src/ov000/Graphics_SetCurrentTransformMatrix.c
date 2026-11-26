#include "types.h"
extern void MI_CpuCopy8(void *a, void *b, u32 n);
extern u8 gCurrentTransformMatrix[];
void Graphics_SetCurrentTransformMatrix(void *a)
{
    MI_CpuCopy8(a, gCurrentTransformMatrix, 0x40);
}
