#include "types.h"

typedef struct { s32 a; void *b; } E;

extern s32 func_02020000(s32);
extern void func_0201ffe8(s32);
extern void func_0201f188(void *);

static inline void fr(void *p)
{
    if (p != 0) {
        func_0201f188(p);
    }
}

#pragma opt_strength_reduction off
s32 func_0208ac30(E *e)
{
    s32 i, n;
    E *p;
    n = 0;
    i = 0;
    goto cond;
body:
    p = &e[i];
    if (e[i].a == 0) goto next;
    if (func_02020000(e[i].a) != 1) {
        n++;
        goto next;
    }
    func_0201ffe8(p->a);
    p->a = 0;
    if (p->b != 0) {
        fr(p->b);
        p->b = 0;
    }
next:
    i++;
cond:
    if (i < 4) goto body;
    return n;
}
#pragma opt_strength_reduction reset
