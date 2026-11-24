#include "types.h"
extern void func_01ff9218(void *, const char *, ...);
extern const char data_0211deac[];
extern u8 *Battle_GetContext(void);
extern s32 func_0205d570(u8 *, u32, u32);
s32 func_020da4b4(u8 *s)
{
    s32 a, b;
    func_01ff9218(s, data_0211deac, &a, &b);
    *(s32 *)(s + 0x208) = func_0205d570(Battle_GetContext() + 0x1b8 + 0x9c00, a & 0xff, b & 0xff);
    return 2;
}
