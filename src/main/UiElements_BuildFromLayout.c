#include "types.h"

typedef struct {
    u8 n;
    u8 b1;
    u8 pad2[2];
    s16 s4;
    s16 s6;
} H;

typedef struct {
    u8 pad0[5];
    u8 b5;
    u8 b6;
    u8 pad7;
    s16 s8;
    s16 sa;
    s16 sc;
    s16 se;
} Sr;

typedef struct {
    Sr *src;
    void *owner;
    u32 f8_0 : 8;
    u32 f8_1 : 8;
    u32 f8_2 : 3;
    u32 t : 3;
    u32 f22 : 1;
    u32 f23 : 1;
    u32 f24 : 2;
    u32 f26 : 1;
    u32 f27 : 1;
    u32 f28 : 1;
    u32 f29 : 1;
    u32 f30 : 2;
    s16 sc;
    s16 se;
    s16 s10;
    s16 s12;
    u8 pad14[0xa];
    u16 h1e;
} El;

typedef struct {
    H *h;
    El **arr;
    s32 n;
    u32 a;
    u8 pad10[4];
    u32 f14;
    u8 pad18[4];
    u32 f1c_0 : 1;
    u32 f1c_1 : 1;
    u32 f1c_2 : 1;
} C;

extern H *func_020a3ad8(u32 a, u32 b);
extern Sr *func_020afa98();
extern s32 UiElement_GetRuntimeSize(u32 t);
extern s32 UiElement_GetDescriptorSize(u32 t);
extern El **Mem_AllocFromHeap(s32 a, s32 b, s32 c, s32 d);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern void func_020afac4(El *e, u32 a);
extern void func_020afea8(El *e, u32 a);
extern void UiImage_InitFromDescriptor(El *e, u32 a, s32 k);
extern void UiElement_InitChildList(El *e, u32 a, u32 x);
extern u16 func_020afe18(El *e);

#pragma opt_strength_reduction off
#pragma opt_lifetimes off

H *UiElements_BuildFromLayout(C *c_, u32 a_, u32 id, u32 arg)
{
    El *e2;
    Sr *p;
    u32 a = a_;
    s32 k;
    H *h;
    C *c = c_;
    El *e;
    s32 i;
    s32 sz;
    s32 m;
    s32 n;

    h = func_020a3ad8(a, id);
    k = 0;
    if (h == 0) {
        return 0;
    }
    n = h->n;
    sz = n * 4;
    p = func_020afa98(h);
    i = 0;
    goto c1;
b1:
    sz += UiElement_GetRuntimeSize(p->b5);
    p = (Sr *)((u8 *)p + UiElement_GetDescriptorSize(p->b5));
    i++;
c1:
    if (i < n) goto b1;
    c->h = h;
    c->n = n;
    {
        s32 fl;
        m = sz;
        fl = sz < 0 ? 0 : (m = sz, 1);
        c->arr = Mem_AllocFromHeap(3, m >= 0 ? m : -m, 2, fl);
    }
    MI_CpuFill8(c->arr, 0, m);
    c->f1c_0 = 1;
    c->f14 = h->b1 << 15;
    c->a = a;
    c->f1c_2 = 0;
    p = func_020afa98(h);
    e = (El *)((u8 *)c->arr + n * 4);
    i = 0;
    goto c2;
b2:
    {
        c->arr[i] = e;
        e->src = p;
        *(u32 *)((u8 *)e + 8) = 0;
        e->t = p->b5;
        e->f22 = p->b6;
        e->sc = p->s8 - h->s4;
        e->se = p->sa - h->s6;
        e->s10 = p->sc;
        e->s12 = p->se;
        e->owner = c;
        e->f8_0 = 0x1f;
        e->f8_1 = 0x1f;
        e->f27 = 0;
        e->f28 = 0;
        e->f23 = p->b6 >> 1;
        e->f24 = p->b6 >> 2;
        e->f26 = p->b6 >> 4;
        ((volatile El *)e)->f29 = 0;
        switch (p->b5) {
        case 1:
            func_020afac4(e, a);
            break;
        case 3:
            func_020afea8(e, a);
            break;
        case 2:
            UiImage_InitFromDescriptor(e, a, k);
            k++;
            break;
        case 4:
            UiElement_InitChildList(e, a, arg);
            break;
        }
        e = (El *)((u8 *)e + UiElement_GetRuntimeSize(p->b5));
        p = (Sr *)((u8 *)p + UiElement_GetDescriptorSize(p->b5));
        i++;
    }
c2:
    if (i < n) goto b2;
    i = 0;
    goto c3;
b3:
    e2 = c->arr[i];
    if (e2->t == 1) {
        e2->h1e = func_020afe18(e2);
    }
    i++;
c3:
    if (i < n) goto b3;
    return h;
}
