#include "types.h"
typedef struct { u32 pad[5]; void *f14; } G;
typedef struct { u8 pad[0x88]; u32 pad0 : 21; u32 f : 1; } P;
extern G data_02131644;
extern P *func_020df1ac(s32);
void func_020e0c78(s32 a, u32 b)
{
    P *p;
    if (data_02131644.f14 == 0 || a == -1) return;
    p = func_020df1ac(a);
    if (p == 0) return;
    p->f = b;
}
