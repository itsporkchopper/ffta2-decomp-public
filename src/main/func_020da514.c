#include "types.h"
extern void func_01ff9218(void *, const char *, ...);
extern const char data_0211deb4[];
extern u8 *func_020672ec(void);
extern u8 *func_0205d828(u8 *, s32);
extern s32 func_020da504(u8 *);
s32 func_020da514(void *s)
{
    s32 a, b;
    u8 *e;
    func_01ff9218(s, data_0211deb4, &a, &b);
    e = func_0205d828(func_020672ec() + 0x1b8 + 0x9c00, a);
    if (e != 0) {
        *(void **)(e + 0x68) = b != 0 ? (void *)func_020da504 : 0;
    }
    return 2;
}
