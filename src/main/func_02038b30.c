#include "types.h"

extern void *func_020389a8(s32);
extern void func_02009650(void *, void *, s32);
extern void func_02039514(void *, s32);

u8 *func_02038b30(u8 *p)
{
    void *q = func_020389a8(p[1]);
    func_02009650(p + 4, q, 0x2c);
    func_02039514(q, 0);
    return p + 0x70;
}
