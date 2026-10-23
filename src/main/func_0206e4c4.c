#include "types.h"
extern u8 *func_020672ec(void);
extern u8 *func_0205d828(u8 *a, s32 b);
extern void func_0205b9cc(u8 *a0, u8 *a1, s32 a2, s32 a3);

void func_0206e4c4(s32 a, s32 b, s32 c)
{
    u8 *h = func_0205d828(func_020672ec() + 0x1b8 + 0x9c00, a);
    if (h == 0) return;
    func_0205b9cc(func_020672ec() + 0x1b8 + 0x9c00, h, b, c);
}
