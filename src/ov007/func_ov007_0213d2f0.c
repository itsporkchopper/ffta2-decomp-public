#include "types.h"
extern void func_ov007_0213b2bc(u32 a);
void func_ov007_0213d2f0(u8 *a)
{
    u32 p;
    if (a == 0 || (p = *(u32 *)(a + 0xec)) == 0) return;
    func_ov007_0213b2bc(p);
}
