#include "types.h"
extern u8 *func_020672ec(void);
extern u8 *func_0205d828(u8 *a, s32 b);
extern void func_020642d8(u8 *a, u8 *b, s32 c, s32 d, s32 e);

void func_0206e1b8(s32 a, s32 b, s32 c, s32 d)
{
    u8 *h = func_0205d828(func_020672ec() + 0x1b8 + 0x9c00, a);
    if (h == 0) return;
    func_020642d8(func_020672ec() + 0x1b8 + 0x9c00, h, b, c, d);
}
