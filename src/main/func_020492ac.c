#include "types.h"
typedef struct { u32 a; u32 b; u32 c; } S;
extern void func_02009594(void *p, u32 v, u32 n);
S *func_020492ac(u32 a, u32 b, u32 n, void *(*alloc)(u32))
{
    S *s;
    u32 sz;
    if (a - b == 0) return 0;
    sz = (n - 1) * 0x18;
    s = alloc(sz + 0x28);
    func_02009594(s, 0, sz + 0x28);
    s->a = a;
    s->b = b;
    s->c = n;
    return s;
}
