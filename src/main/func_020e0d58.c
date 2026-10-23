#include "types.h"
typedef struct { u8 pad[0x24]; u8 sub[0x5e]; u16 h82; } P;
extern P *func_020df1ac(s32);
extern void *func_020b1888(void *, u32);
extern void func_020b02dc(void *, u32, u32);
void func_020e0d58(s32 a, u32 b)
{
    P *p = func_020df1ac(a);
    if (p == 0) return;
    p->h82 = 0xffff;
    func_020b02dc(func_020b1888(p->sub, 2), b, 0);
}
