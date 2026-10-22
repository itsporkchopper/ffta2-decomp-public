#include "types.h"
extern void func_020b48f4(u32 a);
void func_ov007_0213dd8c(u8 *a)
{
    if (a == 0) return;
    func_020b48f4(*(u32 *)(a + 0x3f0));
}
