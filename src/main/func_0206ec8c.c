#include "types.h"
extern u8 *func_020672ec(void);
extern u8 *func_0205d828(u8 *a, s32 b);
extern void func_0205967c(u8 *a, s32 b);
extern void func_02059694(u8 *a, s32 b);
extern void func_0205e974(u8 *a, s32 b);

void func_0206ec8c(s32 a, s32 b)
{
    u8 *h = func_0205d828(func_020672ec() + 0x1b8 + 0x9c00, a);
    if (h == 0) return;
    func_0205967c(h, b);
    func_02059694(h, b == 0);
    func_0205e974(h, 0x1f);
}
