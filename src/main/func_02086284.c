#include "types.h"

extern void func_02086244(void *, void *);

void func_02086284(u8 *o, void *pool)
{
    *(u32 *)o = 0;
    *(u32 *)(o + 4) = 0;
    func_02086244(o + 8, pool);
    func_02086244(o + 0xc, pool);
}
