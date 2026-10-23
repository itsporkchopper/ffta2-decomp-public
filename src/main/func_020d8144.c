#include "types.h"
extern void func_01ff9218(void *, const char *, ...);
extern u8 *func_020672ec(void);
extern void *func_0205d828(void *, s32);
extern const char data_0211dc74[];
extern void func_0205e9ac(void *, s16, s16);
s32 func_020d8144(void *s)
{
    s32 a, b, c;
    func_01ff9218(s, data_0211dc74, &a, &b, &c);
    func_0205e9ac(func_0205d828(func_020672ec() + 0x1b8 + 0x9c00, a), b, c);
    return 2;
}
