#include "types.h"

typedef struct {
    u8 f0, f1, f2, f3, f4, f5, f6, f7, f8;
    u8 f9[1];
    u8 fa[11];
    u8 f15;
    u8 b0 : 1;
    u8 b1 : 1;
    u8 pad17[1];
    u16 h18, h1a, h1c, h1e, h20, h22, h24, h26, h28, h2a;
    void *p[16];
} O;

void EfxSequenceResource_InitDescriptor(O *o)
{
    s32 i;
    o->h18 = 0;
    o->h1a = 0;
    o->h1c = 0;
    o->h1e = 0;
    o->h20 = 0;
    o->h22 = 0;
    o->h24 = 0;
    o->h26 = 0;
    o->h2a = 0;
    o->h28 = 0;
    o->f0 = 0;
    o->f1 = 0;
    o->f2 = 0;
    o->f3 = 0;
    o->f4 = 0;
    o->f5 = 0;
    o->f6 = 0;
    o->f7 = 0;
    o->f8 = 0;
    o->f15 = 1;
    o->b0 = 0;
    o->b1 = 0;
    i = 0;
    goto c1;
b1:
    o->f9[i] = 0;
    i++;
c1:
    if (i < 1) goto b1;
    i = 0;
    goto c2;
b2:
    o->p[i] = 0;
    i++;
c2:
    if (i < 16) goto b2;
}
