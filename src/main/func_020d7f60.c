#include "types.h"
extern void func_01ff9218(void *, const char *, ...);
extern u8 *func_020672ec(void);
extern void *func_0205d828(void *, s32);
extern const char data_0211dc54[];
extern void func_02059578(void *, void *, s32);
s32 func_020d7f60(void *s)
{
    s32 a, b;
    void *p;
    func_01ff9218(s, data_0211dc54, &a, &b);
    p = func_0205d828(func_020672ec() + 0x1b8 + 0x9c00, a);
    func_02059578(func_020672ec() + 0x1b8 + 0x9c00, p, b);
    return 2;
}
