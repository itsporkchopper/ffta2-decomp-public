#include "types.h"

typedef struct T {
    u8 pad0[4];
    u32 f4;
    u8 pad8[0x10];
    u8 f18;
    u8 pad19[0x52];
    u8 f6b;
    u8 pad6c[0xc];
    u32 g0 : 2;
    u32 g2 : 1;
    u32 g3 : 1;
    u32 g4 : 1;
} T;

typedef struct { T *a[0x1c]; T *t[0x1c]; } Tab;

extern Tab data_02130fc8;
extern void UiObj_SortChildrenByPriority(T *t);
extern void UiObj_RebuildOrderedRegistry(u32 a);
extern s32 UiObj_CompleteHideTransition(T *t);
extern T *UiObj_StepPreorderCursor(T *t, T **out);

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
void UiObj_UpdateOrderingAndVisibility(u32 a)
{
    T *n;
    Tab *tb = &data_02130fc8;
    s32 flag = 0;
    s32 i;
    T *o;
    i = flag;
    goto c1;
b1:
    o = tb->a[i];
    if (o == 0) goto x1;
    if (o->f6b != a) goto x1;
    if (o->g3 != 0) {
        o->g3 = 0;
        flag = 1;
    }
    if (o->g4 == 0) goto x1;
    UiObj_SortChildrenByPriority(o);
    o->g4 = 0;
x1:
    i++;
c1:
    if (i < 0x1c) goto b1;
    if (flag != 0) {
        UiObj_RebuildOrderedRegistry(a);
    }
    i = 0;
    goto c2;
b2:
    o = tb->t[i];
    if (o == 0) goto x2;
    if (o->f4 != 0) return;
    if (o->g2 == 0) goto x2;
    if (o->f6b != a) goto x2;
    if (UiObj_CompleteHideTransition(o) != 0) goto x2;
    if (o->f18 == 0) goto x2;
    for (;;) {
        o = UiObj_StepPreorderCursor(o, &n);
        if (o == 0) break;
        if (n == 0) continue;
        if (n->g2 == 0) continue;
        if (n->f6b != a) continue;
        UiObj_CompleteHideTransition(n);
    }
x2:
    i++;
c2:
    if (i < 0x1c) goto b2;
}
#pragma opt_strength_reduction reset
#pragma opt_lifetimes reset
