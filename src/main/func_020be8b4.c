#include "types.h"
extern s32 func_020bdd30(u8 *self, u8 *a, u8 *b, s32 c);
extern u32 func_020b4e18(u32 a, s32 b);
s32 func_020be8b4(u8 *self, u8 *a, u8 *b)
{
    u32 save = *(u32 *)(self + 0x7c);
    *(u32 *)(self + 0x7c) = *(u32 *)(self + 0x5b0);
    *(u16 *)(self + 0x7da) = func_020b4e18(*(u32 *)(self + 0x7c), 0x1f);
    *(u16 *)(self + 0x7dc) = func_020b4e18(*(u32 *)(self + 0x7c), 0x1d);
    func_020bdd30(self, a, b, 2);
    *(u32 *)(self + 0x7c) = save;
}
