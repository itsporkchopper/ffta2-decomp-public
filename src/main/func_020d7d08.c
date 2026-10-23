#include "types.h"
extern void func_01ff9218(void *, const char *, ...);
extern u8 *func_020672ec(void);
extern void *func_0205d828(void *, s32);
extern const char data_0211dc24[];
extern void func_0205e974(void *, u32);
s32 func_020d7d08(void *s)
{
    s32 a, b;
    func_01ff9218(s, data_0211dc24, &a, &b);
    func_0205e974(func_0205d828(func_020672ec() + 0x1b8 + 0x9c00, a), (u8)b);
    return 2;
}
