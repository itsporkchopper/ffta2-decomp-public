#include "types.h"

extern s32 func_02093c0c(void);
extern u32 func_02093c1c(void);
extern u8 *func_020bcb88(void);
extern void func_02085078(s32, u32, u32, u32);

void func_02098690(u32 a)
{
    s32 x = func_02093c0c();
    u32 y = func_02093c1c();
    u8 *p = func_020bcb88();
    if (x == -1) return;
    func_02085078(x, y, p[0x12], a);
}
