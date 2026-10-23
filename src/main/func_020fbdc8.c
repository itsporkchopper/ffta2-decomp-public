#include "types.h"
extern void *func_020fad98(void *);
extern u32 func_020fbd7c(void *, void *);
extern u32 func_020b4e18(void *, u32);
extern void func_020f1358(u32, u32);
static inline s32 chk(void *id) { return (func_020b4e18(id, 8) & 1) != 0; }
u32 func_020fbdc8(void *a, void *b, void *c)
{
    u32 n = func_020fbd7c(c, func_020fad98(b));
    if (chk(c)) return n;
    func_020f1358(n, 1);
    return n;
}
