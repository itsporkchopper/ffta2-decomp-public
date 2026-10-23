#include "types.h"

extern void func_0210b144(void *p, u32 id, u32 mask, u32 set);

void func_0210cdcc(u8 *o, u32 id, u32 set)
{
    u8 *p = 0;
    if (o == 0) return;
    if (o[0x7c] == 0x13) p = o + 0x374;
    if (p == 0) return;
    func_0210b144(p, id, 2, set);
}
