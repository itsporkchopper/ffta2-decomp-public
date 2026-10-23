#include "types.h"
typedef struct { u16 a, b; } E;
extern E *func_020f1234(u32 id, s32 *n);
void func_020f1f18(E *a, E *b)
{
    s32 n;
    E s;
    E *p, *q;
    s32 i1, i2, i;
    u32 x, y;
    if (a == 0 || b == 0) return;
    p = func_020f1234(a->a, &n);
    i1 = -1;
    i2 = i1;
    q = p;
    i = 0;
    goto c0;
b0:
    {
        u32 id = q->a;
        q++;
        if (id == b->a) i1 = i;
        if (id == a->a) i2 = i;
        i++;
    }
c0:
    if (i < n) goto b0;
    if (i1 < 0 || i2 < 0) return;
    if (i1 == i2) return;
    x = b->a;
    y = b->b;
    if (i1 < i2) {
        i = i1;
        s.a = x;
        s.b = y;
        goto c1;
    b1:
        p[i] = p[i + 1];
        i++;
    c1:
        if (i < i2) goto b1;
        p[i2] = s;
    } else {
        i = i1;
        s.a = x;
        s.b = y;
        goto c2;
    b2:
        p[i] = p[i - 1];
        i--;
    c2:
        if (i > i2) goto b2;
        p[i2] = s;
    }
}
