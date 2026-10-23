#include "types.h"

#pragma opt_strength_reduction off
typedef struct { u32 a; u16 b; u8 c; } H;
extern u32 func_0201eb88(u32 a, void *b, u32 c);
extern void func_02009650(void *src, void *dst, u32 n);
extern u32 func_0210d568(void *p, u32 n);
extern void func_0210cf6c(s32 a);
extern u32 func_0210cf7c(void);

void func_0210d6f4(u8 *p, void *src)
{
    H *h = (H *)p;
    u32 i;
    u8 *q;
    h->a = 0;
    h->b = 2;
    h->c = func_0201eb88(0, src, 2);
    func_02009650(src, p + 8, 0x3400);
    h->a = func_0210d568(p, 0x3408);
    func_0210cf6c((s8)h->c);
    q = p + 8;
    i = 0;
    goto c;
b:
    q[i] = q[i] + func_0210cf7c();
    i++;
c:
    if (i < 0x3400) goto b;
}
