#include "types.h"

extern void func_02020080(u8 *src, s16 *dst, s32 n, s32 *st);

void func_02020154(u8 *a, s16 *b, s16 *c, s32 *d, s32 *e)
{
    s32 i = 3;
    goto cond;
body:
    func_02020080(a, b, 0x100, d);
    b += 0x100;
    func_02020080(a + 0x80, c, 0x100, e);
    a += 0x100;
    c += 0x100;
    i--;
cond:
    if (i >= 0) goto body;
}
