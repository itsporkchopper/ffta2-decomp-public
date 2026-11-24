#include "types.h"

extern s32 func_0201fe38(void);
extern s32 func_0201fea0(void);
extern s32 Mem_AllocFromHeap(s32, s32, s32, s32);
extern void func_0201ffa4(s32, s32, s32);
extern void func_0201ffe8(s32);

s32 func_0208aca4(void)
{
    s32 a, v, r;
    a = func_0201fe38();
    v = func_0201fea0();
    r = Mem_AllocFromHeap(0, v >= 0 ? v : -v, 5, 0);
    func_0201ffa4(a, r, v);
    func_0201ffe8(a);
    return r;
}
