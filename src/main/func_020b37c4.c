#include "types.h"

typedef struct T {
    u8 pad0[0x22];
    u16 h22;
} T;

typedef struct O {
    u8 pad0[0x7c];
    T *f7c;
    u8 pad80[0xc];
    void *f8c;
    u8 pad90[2];
    u16 h92;
    s16 h94;
    s16 h96;
    u8 pad98[4];
    s16 h9c;
    s16 h9e;
    s16 ha0;
    u8 pada2[8];
    s16 haa;
    u8 padac[0x12];
} O;

extern s32 _s32_div_f(s32 a, s32 b);
extern void UiObj_SetRect(T *t, s32 a, s32 b, u32 c, u32 d);
extern u32 UiList_GetVisibleRowCount(O *o);
extern s32 func_020b379c(O *o, s32 n);
extern void func_020b38ec(O *o, s32 n);
extern void func_020b4c84(O *o, void *p, u32 a, s32 b);
extern void func_020b1834(void *p);

void func_020b37c4(O *o, s32 a, s32 b, s32 c)
{
    T *t;
    u32 v;
    u32 u;
    if (o == 0) {
        return;
    }
    t = o->f7c;
    o->ha0 = b;
    o->h9e = a;
    o->h9c = _s32_div_f(b + o->h9e - 1, o->h9e);
    UiObj_SetRect(t, 0, 0, (u16)(o->h94 * o->h9e), (u16)(o->h96 * o->h9c));
    v = UiList_GetVisibleRowCount(o) & 0xff;
    if (o->h92 > t->h22) {
        u = func_020b379c(o, t->h22);
    } else {
        u = func_020b379c(o, o->h92);
    }
    u &= 0xff;
    if (c != 0) {
        return;
    }
    if (v != u) {
        func_020b38ec(o, u);
    }
    if ((s32)UiList_GetVisibleRowCount(o) >= o->h9c) {
        o->haa = 0;
    } else {
        o->haa = 1;
    }
    if (o->f8c != 0) {
        func_020b4c84(o, o->f8c, *(u16 *)((u8 *)o + 0xbc), ((s32)(*(u32 *)((u8 *)o + 0xc4) << 19)) >> 31);
    }
    if (o != 0 && o->f7c != 0) {
        func_020b1834((u8 *)o->f7c + 0x24);
    }
}
