#include "types.h"
extern void func_01ff9218(void *, const char *, ...);
extern u8 *func_020672ec(void);
extern void *func_0205d828(void *, s32);
extern const char data_0211dc64[];
extern void func_0205e9c0(void *, u16);
s32 func_020d8010(void *s)
{
    s32 a, b;
    func_01ff9218(s, data_0211dc64, &a, &b);
    func_0205e9c0(func_0205d828(func_020672ec() + 0x1b8 + 0x9c00, a), b);
    return 2;
}
