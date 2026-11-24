#include "types.h"
typedef struct {
    u8 p0[0xc];
    u32 f0c;
    u8 p10[0x2e];
    u8 f3e;
    u8 p3f[0x15];
} E;
typedef struct { u8 p[0x150]; void *f150; } Q;
typedef struct { u8 p[0x10]; Q *f10; } R;
typedef struct { u8 p[0x74]; R *f74; } S;
typedef struct {
    u8 p0[0x10];
    S *f10;
    s16 h14;
    u8 p16[6];
    E e[1];
} O;
extern void *List_Remove(void *a, void *b);
extern void MI_CpuFill8(void *p, s32 v, u32 n);
#pragma opt_strength_reduction off
E *UnitActorAfterimage_AcquireInstance(O *o)
{
    E *best = o->e;
    Q *q = o->f10->f74->f10;
    s32 i = 0;
    goto c;
b:
    if (o->e[i].f0c == 0) {
        return &o->e[i];
    }
    if (o->e[i].f3e < best->f3e) {
        best = &o->e[i];
    }
    i++;
c:
    if (i < ((volatile O *)o)->h14) goto b;
    q->f150 = List_Remove(q->f150, best);
    MI_CpuFill8(best, 0, 0x54);
    return best;
}
