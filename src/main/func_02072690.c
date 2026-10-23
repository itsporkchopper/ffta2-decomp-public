#include "types.h"
extern void func_0207261c(void *o, s32 v);
extern s32 func_020415ec(s32 a, void *b);
extern void func_0201f188(void *a);
typedef struct { u8 pad[0x14]; s32 f14; } P;
typedef struct { u8 pad[0x3c]; s32 f3c; s32 f40; s32 f44; } O;
void func_02072690(P *p, O *o)
{
    s32 v;
    v = o->f40;
    goto c1;
b1: func_0207261c(o, v);
    v = o->f40;
c1: if (v != 0) goto b1;
    v = o->f3c;
    goto c2;
b2: func_0207261c(o, v);
    v = o->f3c;
c2: if (v != 0) goto b2;
    v = o->f44;
    goto c3;
b3: func_0207261c(o, v);
    v = o->f44;
c3: if (v != 0) goto b3;
    p->f14 = func_020415ec(p->f14, o);
    func_0201f188(o);
}
