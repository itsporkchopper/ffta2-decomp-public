#include "types.h"
extern u32 func_020b4e18(u32 a, u32 b);
extern u32 func_020b6140(u32 a, u32 b);
static inline s32 chk(u32 p) { return (func_020b4e18(p, 8) & 1) != 0; }
u32 func_020a48b0(u32 p)
{
    if (p == 0) return 0;
    return func_020b6140(p, chk(p) ? 0x50 : 0x4f);
}
