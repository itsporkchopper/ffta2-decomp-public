#include "types.h"
extern void func_02072690(void *p, s32 o);
extern s32 func_020415ec(s32 a, void *b);
extern void func_0201f188(void *a);
typedef struct { u8 pad[0x14]; s32 f14; void *f18; } P;
void func_0207270c(P *p)
{
    void *q;
    s32 v;
    if (p == 0) return;
    v = p->f14;
    goto c1;
b1: func_02072690(p, v);
    v = p->f14;
c1: if (v != 0) goto b1;
    q = p->f18;
    goto c2;
b2:
    p->f18 = (void *)func_020415ec((s32)q, q);
    func_0201f188(q);
    q = p->f18;
c2: if (q != 0) goto b2;
    if (p != 0) func_0201f188(p);
}
