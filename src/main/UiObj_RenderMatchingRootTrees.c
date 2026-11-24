#include "types.h"

typedef struct B {
    u8 m[0x38];
    s32 f38;
    u8 f3c;
    u8 f3d;
    u8 pad[2];
} B;

typedef struct E {
    void *p;
    B b;
} E;

typedef struct T {
    u8 pad0[4];
    struct T *f4;
    u8 pad8[0x10];
    u8 f18;
    u8 pad19[0x52];
    u8 f6b;
    u8 pad6c[0xc];
    u32 g0 : 2;
    u32 g2 : 1;
} T;

typedef struct { T *a[0x1c]; T *t[0x1c]; } Tab;

extern Tab (data_02130fc8);
extern void MTX_Identity43_(B *b);
extern void MI_Copy48B(B *src, B *dst);
extern B *UiObj_RenderWithContext(T *t, B *b);
extern T *UiObj_StepPreorderCursor(T *t, T **out);

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_propagation off
void UiObj_RenderMatchingRootTrees(u32 a)
{
    E e[4];
    T *n;
    s32 i;
    T *o;
    s32 k;
    s32 flag;
    signed long cnt;
    B *pb0;
    s32 idx;
    B *u;
    T *cur;
    B *pb;
    B *u2;
    e[0].p = (void *)0;
    MTX_Identity43_(&e[0].b);
    i = 0;
    pb0 = &e[0].b;
    pb0->f3c = 0x80;
    pb0->f3d = 0x80;
    pb0->f38 = i;
    goto icond;
ibody:
    o = data_02130fc8.t[i];
    if (o == 0) goto inext;
    if (o->f4 != 0) goto inext;
    if (o->g2 == 0) goto inext;
    if (o->f6b != a) goto inext;
    u = UiObj_RenderWithContext(o, pb0);
    pb0->f38 = u->f38;
    if (o->f18 == 0) goto inext;
    pb = &e[1].b;
    e[1].p = o;
    MI_Copy48B(u, pb);
    pb->f3c = u->f3c;
    pb->f3d = u->f3d;
    pb->f38 = u->f38;
    cur = o;
    cnt = 2;
    idx = 1;
    for (;;) {
        o = UiObj_StepPreorderCursor(cur, &n);
        if (o == 0) break;
        flag = 0;
        if (o != cur) {
            k = 0;
            goto kcond;
kbody:
            {
                void *w = n->f4;
                if (e[k].p == w) {
                    idx = k;
                    goto kdone;
                }
            }
            k++;
kcond:
            if (k < cnt) goto kbody;
kdone:
            if (k == cnt) {
                idx = cnt - 1;
            }
            cnt = k + 1;
            cur = o;
            flag = 1;
        }
        if (n == 0) continue;
        u2 = UiObj_RenderWithContext(n, &e[idx].b);
        *(s32 *)((u8 *)&e[0].b.f38 + cnt * 0x44) = u2->f38;
        e[0].b.f38 = u2->f38;
        if (flag == 0) continue;
        if (cnt >= 4) continue;
        e[cnt].p = n;
        {
            B *bp = &e[cnt].b;
            MI_Copy48B(u2, bp);
            bp->f3c = u2->f3c;
            bp->f3d = u2->f3d;
            bp->f38 = u2->f38;
        }
        idx = cnt;
        cnt++;
    }
inext:
    i++;
icond:
    if (i < 0x1c) goto ibody;
}
