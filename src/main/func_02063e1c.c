#include "types.h"
extern void func_0203f438(u32);
void func_02063e1c(u8 *p)
{
    u8 *q = *(u8 **)(p + 0x74);
    if (q == 0) return;
    func_0203f438(*(u32 *)(q + 0x10));
}
