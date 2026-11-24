#include "types.h"
extern void func_020b4e18(void *a, s32 b);
extern void MI_CpuCopy8(void *a, void *b, s32 c);
void func_0205d62c(void *a, void *b)
{
    func_020b4e18(b, 0x27);
    MI_CpuCopy8(a, a, 0xc);
}
