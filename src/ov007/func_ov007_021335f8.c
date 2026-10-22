#include "types.h"

extern u32 func_020b4e18(u32 a, u32 b);
extern BOOL func_ov007_02133120(u16 *p, s32 a, s32 lim);

BOOL func_ov007_021335f8(u32 *a, u16 *p)
{
    u32 r = func_020b4e18(a[0], 0xe);
    return func_ov007_02133120(p, ((u8 *)a)[8], r);
}
