#include "types.h"
typedef struct { u32 pad[5]; void *f14; } G;
extern G data_02131644;
extern u8 *func_020df1ac(s32);
extern void func_020ca724(u8 *, u32);
void func_020e0c38(s32 a, u32 b)
{
    u8 *p;
    if (data_02131644.f14 == 0 || a == -1) return;
    p = func_020df1ac(a);
    if (p == 0) return;
    func_020ca724(p + 0x8c, b & 0xff);
}
