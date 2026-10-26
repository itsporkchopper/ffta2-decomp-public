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
extern void func_ov000_01ffad40(void);
extern void func_02007b7c(u32, u32);
extern void func_01ff85b8(s32, u32, u32);

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_loop_invariants off
void func_ov000_01ffada4(void)
{
    u32 i;
    ElemB *e;
    ElemB *e3;
    vu32 *g = (vu32 *)0x4000440;
    u32 z = 0;
    g[0] = z;
    g[5] = z;
    g[0] = 2;
    g[5] = z;
    func_ov000_01ffad40();
    i = 0;
    goto c1;
b1:
    e = data_027e1070->b + i;
    if (e->type == 0x11) goto n1;
    func_02007b7c(e->a, e->b);
    func_01ff85b8(3, e->a, e->b);
n1:
    i++;
c1:
    if (i < data_027e1070->nb) goto b1;
    i = 0;
    goto c2;
b2:
    func_02007b7c(data_027e1070->a[i].a, data_027e1070->a[i].b);
    func_01ff85b8(3, data_027e1070->a[i].a, data_027e1070->a[i].b);
    i++;
c2:
    if (i < (*(Ctx *volatile *)&data_027e1070)->na) goto b2;
    i = 0;
    goto c3;
b3:
    e3 = data_027e1070->b + i;
    if (e3->type == 0x12) goto n3;
    func_02007b7c(e3->a, e3->b);
    func_01ff85b8(3, e3->a, e3->b);
n3:
    i++;
c3:
    if (i < data_027e1070->nb) goto b3;
}
