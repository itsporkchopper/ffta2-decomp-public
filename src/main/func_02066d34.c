#include "types.h"
extern BOOL func_02066c00(s32 a, u8 *x, u8 *y);
extern s32 func_020475bc(s32 a, s32 b);
extern s32 func_02049d5c(void);
u32 func_02066d34(s32 a, s32 b, s32 c)
{
    u8 x, y;
    if (func_02066c00(a, &x, &y) != 0)
        return func_020475bc((s8)(x - b), (s8)(y - c));
    return (u8)(func_02049d5c() % 4);
}
