#include "types.h"
extern u32 func_020313d0(void);
extern void func_020d1e80(u32);
u32 func_020d1e5c(u32 a)
{
    u32 r = func_020313d0();
    if (r == 0) return r;
    func_020d1e80(a);
    return r;
}
