#include "types.h"

typedef struct { u32 a, b, c, type; } ElemB;
typedef struct { u32 a, b, c; } ElemA;
typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    ElemA *a;
    u32 capA;
    u32 na;
    ElemB *b;
    u32 capB;
    u32 nb;
} Ctx;
extern Ctx *data_027e1070;

void func_ov000_01ffaf1c(u32 a, u32 b, u32 c, s32 d) {
    Ctx *p = data_027e1070;
    u32 n = p->nb;
    ElemB *e;
    ElemB *base;
    if (n + 1 >= p->capB) return;
    base = p->b;
    base[n].a = a;
    e = base + n;
    e->b = b;
    e->c = c;
    if (d < 2) e->type = 0x11;
    else e->type = 0x12;
    data_027e1070->nb++;
}
