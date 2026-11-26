#include "types.h"

typedef struct {
    u8 pad0;
    u8 b1;
    u16 n;
    u16 a;
    u16 b;
} T;
typedef struct {
    u8 pad[0x9e];
    s16 h9e;
} W;
typedef struct {
    u8 pad[0x84];
    u8 idx;
    u8 pad2[0x1d8 - 0x85];
    W *w;
} O;

extern u8 data_ov007_021428e4[];
extern void func_020b3990(W *w, u32 v);
extern void UiList_ConfigureGrid(W *w, s32 a, s32 b, s32 c);
extern void UiList_SetVisibleRowCount(W *w, s32 v);
extern void func_020b3be0(W *w, u32 a, u32 b, u32 c);

void MenuWidget_ConfigureListRecordGrid(O *o, T *t, u32 flag)
{
    s32 v;
    u32 p;
    s16 k;
    if (flag != 0) {
        k = o->idx;
        func_020b3990(o->w, data_ov007_021428e4[k * 10]);
    }
    UiList_ConfigureGrid(o->w, o->w->h9e, (s16)t->n, 0);
    k = o->idx;
    v = data_ov007_021428e4[k * 10];
    if (v > t->n) {
        v = (s16)t->n;
    }
    UiList_SetVisibleRowCount(o->w, v);
    if (t->n <= v) {
        t->a = 0;
    } else if (t->n - t->a < v) {
        t->a = t->n - v;
    }
    if (t->b1 == 0xff) {
        p = t->b;
    } else {
        p = (u16)(t->a + t->b1);
    }
    if (p >= t->n) {
        p = (u16)(t->n - 1);
    }
    t->b = p;
    func_020b3be0(o->w, t->a, t->b, 0);
}
