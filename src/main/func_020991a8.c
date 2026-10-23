#include "types.h"

typedef struct { u8 pad[0xc]; u8 fc; } CB;
typedef struct { CB *f0; } P;
typedef struct { u32 f0; u32 f4; P *f8; } S;

extern void func_0201f188(P *);

void func_020991a8(S *s)
{
    P *p = s->f8;
    CB *cb = p->f0;
    if (cb != 0) cb->fc = 1;
    func_0201f188(p);
    s->f8 = 0;
}
