#include "types.h"

extern u8 *List_FindByKey(u32 a, u32 b);
extern u32 func_0203e460(u32 a);

typedef struct {
    u8 pad[0x10];
    u8 *f10;
    u8 pad2[0x1c - 0x14];
    u16 f1c;
} A;

typedef struct {
    u8 pad[0x30];
    A *f30;
    u8 pad2[4];
    u8 *f38;
    u8 pad3[0x5b - 0x3c];
    u8 f5b;
} O;

typedef struct {
    u8 pad[0x5fa0];
    u8 *fa0;
} G;

u32 func_0203edf8(G *g, O *o, u32 *out)
{
    u8 *t;
    u32 r;
    if (o->f30 == 0) return 0;
    if (o->f38 == 0) return 0;
    t = List_FindByKey(*(u32 *)(g->fa0 + 0x3dcc), o->f30->f1c);
    r = func_0203e460(o->f30->f10[3]);
    *out = *(u32 *)(t + 0x10) + o->f38[1] * 16 + o->f5b * r;
    return func_0203e460(o->f30->f10[3]);
}
