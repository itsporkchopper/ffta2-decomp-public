#include "types.h"
extern const char data_0211dc00[];
extern void func_01ff9218(void *, const char *, ...);
extern u8 *func_020672ec(void);
extern void *func_0205d828(void *, s32);
extern void func_0205da40(void *, s16, s16, s16);
s32 func_020d79e0(void *self)
{
    s32 a, b, c, d;
    func_01ff9218(self, data_0211dc00, &a, &b, &c, &d);
    func_0205da40(func_0205d828(func_020672ec() + 0x1b8 + 0x9c00, a), b, c, d);
    return 2;
}
