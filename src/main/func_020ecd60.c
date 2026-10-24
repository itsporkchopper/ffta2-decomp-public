#include "types.h"

typedef struct { u8 b0, b1; u16 h2; s16 a, b, c; } E;
typedef struct { u16 f0; u16 n; u32 pad; E e[1]; } S;
extern void func_02009650(void *dst, void *src, u32 n);

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
void func_020ecd60(S *s)
{
    s32 i = 0;
    goto c1;
b1:
    {
        E *e = &s->e[i];
        i++;
        if (e->b1 != 0) e->b1--;
    }
c1:
    if (i < s->n) goto b1;
    i = 0;
    goto c2;
b2:
    {
        E *e = &s->e[i];
        if (e->b1 != 0) { i++; goto c2; }
        if (s->n - i != 0) func_02009650(e + 1, e, (s->n - i) * 10);
        s->n--;
    }
c2:
    if (i < s->n) goto b2;
}
