#include "types.h"
extern void Unit_GetProperty(void *a, s32 b);
extern void MI_CpuCopy8(void *a, void *b, s32 c);
void Unit_SelfCopyTwelveByteBuffer(void *a, void *b)
{
    Unit_GetProperty(b, 0x27);
    MI_CpuCopy8(a, a, 0xc);
}
