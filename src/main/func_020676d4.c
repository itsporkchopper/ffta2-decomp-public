#include "types.h"
extern u8 *func_020672ec(void);
extern void func_0206764c(u32);
extern void func_0203a94c(u32, const void *);
extern u32 func_0203a9c4(u32, u32, u32);
extern s32 func_02082580(u32);
extern void func_02082618(u8 *, u32);
extern const u8 data_0211c4c8[];
u32 func_020676d4(void)
{
    u32 r;
    func_0206764c(*(u32 *)(func_020672ec() + 0xc90c));
    func_0203a94c(*(u32 *)(func_020672ec() + 0xc910), data_0211c4c8);
    r = func_0203a9c4(*(u32 *)(func_020672ec() + 0xc910), 3, 1);
    if (*(u32 *)(func_020672ec() + 0xc91c) != 0) {
        if (func_02082580(*(u32 *)(func_020672ec() + 0xc91c)) != 0) {
            u8 *b = func_020672ec();
            func_02082618(b, *(u32 *)(func_020672ec() + 0xc91c));
        }
    }
    return r;
}
