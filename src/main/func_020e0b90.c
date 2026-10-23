#include "types.h"
typedef struct { u32 pad[5]; void *f14; } G;
extern G data_02131644;
extern void *func_020df1ac(s32);
extern void func_020dea48(void *, u32);
void func_020e0b90(s32 a)
{
    void *p;
    if (data_02131644.f14 == 0 || a == -1) return;
    p = func_020df1ac(a);
    if (p == 0) return;
    func_020dea48(p, 0);
}
