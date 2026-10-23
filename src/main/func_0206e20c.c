#include "types.h"
extern u8 *func_020672ec(void);
extern u8 *func_0205d828(u8 *a, s32 b);
extern void func_0206433c(u8 *a, u8 *b);

void func_0206e20c(s32 a)
{
    u8 *h = func_0205d828(func_020672ec() + 0x1b8 + 0x9c00, a);
    if (h == 0) return;
    func_0206433c(func_020672ec() + 0x1b8 + 0x9c00, h);
}
