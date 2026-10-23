#include "types.h"
typedef struct { u32 pad[5]; void *f14; } G;
extern G data_02131644;
extern void *func_020df1ac(s32);
extern void func_020de878(void *, u32);
void func_020e0bfc(s32 a, u32 b)
{
    void *p;
    if (data_02131644.f14 == 0 || a == -1) return;
    p = func_020df1ac(a);
    if (p == 0) return;
    func_020de878(p, b);
}
