#include "types.h"
extern u8 *func_020672ec(void);
extern u8 *func_0205d828(u8 *a, s32 b);
extern void func_02059b60(u8 *a, u8 *b, s32 c);

void func_0206e100(s32 a)
{
    u8 *h = func_0205d828(func_020672ec() + 0x1b8 + 0x9c00, a);
    if (h == 0) return;
    func_02059b60(func_020672ec() + 0x1b8 + 0x9c00, h, 0);
}
