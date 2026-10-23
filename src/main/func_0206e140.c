#include "types.h"
extern u8 *func_020672ec(void);
extern u8 *func_0205d828(u8 *a, s32 b);
extern void func_0205c2f4(u8 *a, u8 *b, s32 c, s32 d, s32 e, s32 f);

void func_0206e140(s32 a, s32 b, s32 c, s32 d, s32 e)
{
    u8 *h = func_0205d828(func_020672ec() + 0x1b8 + 0x9c00, a);
    u8 f;
    if (h == 0) return;
    f = (e != 0) ? 2 : 1;
    func_0205c2f4(func_020672ec() + 0x1b8 + 0x9c00, h, b, c, d, f);
}
