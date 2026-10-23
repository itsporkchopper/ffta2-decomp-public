#include "types.h"
extern u8 *func_020672ec(void);
extern void *func_0205d828(void *, s32);
extern void func_02066f54(void *, s32);
void func_0206d758(s32 a, s32 b)
{
    void *p = func_0205d828(func_020672ec() + 0x1b8 + 0x9c00, a);
    if (p == 0) return;
    func_02066f54(p, b);
}
