#include "types.h"
extern s32 func_020bb9e0(s32 a, s32 b, u32 *c, s32 d);
extern void func_020110d0(u32 *base, s32 n, s32 size, void *cmp, s32 e);
extern s32 func_02062140(u32 a);
extern s32 func_020669e4(u32 *a, u32 *b);
u32 func_02066ab0(void)
{
    u32 list[12];
    s32 n = func_020bb9e0(5, 0, list, 12);
    if (n == 0)
        return 0;
    func_020110d0(list, n, 4, func_020669e4, 0);
    if (func_02062140(list[0]) != 0)
        return list[0];
    return 0;
}
