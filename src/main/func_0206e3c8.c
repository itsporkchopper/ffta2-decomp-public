#include "types.h"
extern u8 *func_020672ec(void);
extern u8 *func_0205d828(u8 *a, s32 b);
extern void func_02059cdc(u8 *a0, u8 *a1, s32 a2, s32 a3);

void func_0206e3c8(s32 a, s32 b, s32 c)
{
    u8 *h = func_0205d828(func_020672ec() + 0x1b8 + 0x9c00, a);
    if (h == 0) return;
    func_02059cdc(func_020672ec() + 0x1b8 + 0x9c00, h, b, c);
}
