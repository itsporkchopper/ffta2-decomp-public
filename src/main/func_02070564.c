#include "types.h"
typedef struct {
    u32 flags;
    s32 f4;
    s32 f8;
    u8 pad[0x1c];
    u32 f28_0 : 4;
    u32 on : 1;
} E;
typedef struct {
    u32 flags;
    s32 f4;
    s32 f8;
    u8 pad[0x20];
} Q;
#pragma opt_strength_reduction off
void func_02070564(E *e, s32 n, s16 *x, s16 *y)
{
    s32 i;
    E *p;
    Q *q = (Q *)e;
    *x = 0;
    *y = 0;
    i = 0;
    goto cond;
body:
    p = &e[i];
    if (p->on) {
        if (p->flags & 1) {
            if (p->flags & 4) *x += p->f8;
            if (p->flags & 8) *y += q[i].f8;
        }
        if (p->flags & 2) {
            if (p->flags & 4) *x -= q[i].f8;
            if (p->flags & 8) *y -= q[i].f8;
        }
    }
    i++;
cond:
    if (i < n) goto body;
}
