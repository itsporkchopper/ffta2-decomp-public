#include "types.h"

extern void func_020110d0(s32 a, s32 b, s32 c, void *cmp, s32 e);
extern s32 func_02060dc4(void *a, void *b);

void func_02060ec4(s32 a, s32 b)
{
    func_020110d0(a, b, 0xc, func_02060dc4, 0);
}
