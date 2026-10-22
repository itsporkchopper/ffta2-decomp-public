#include "types.h"
typedef struct C { u8 p0[8]; u32 f8; u32 fc; u32 f10; u32 f14; } C;
typedef struct S { u32 f0; u8 f4[1]; } S;
extern C *func_0201b19c(u32 a, u32 b, u32 c);
extern void *func_0201a87c(void *l, void *c);
extern void func_0201a6fc(void *l, void *c);
u8 *func_0201c5dc(S *s, u32 a, u32 b, u32 c, u32 d)
{
    C *n = func_0201b19c(s->f0, ((a + 0x1f) & ~0x1f) + 0x20, 0x20);
    void *t;
    if (n == 0) return 0;
    t = func_0201a87c(s->f4, 0);
    n->f8 = a;
    n->fc = b;
    n->f10 = c;
    n->f14 = d;
    func_0201a6fc(t, n);
    return (u8 *)n + 0x20;
}
