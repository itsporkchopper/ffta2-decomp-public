#include "types.h"

typedef struct {
    u32 a, b, c, d;
} U;

typedef struct {
    u32 a;
    u32 b;
    u32 c;
    u32 d;
    u16 e;
    u16 f;
    u32 g;
    u32 h;
    u32 i;
    u32 f0 : 1;
    u32 f1 : 1;
    u32 f2 : 1;
    u32 f3 : 1;
    u32 f4 : 1;
    u32 f5 : 1;
    u32 f6 : 1;
} T;

typedef struct { u8 pad0[0xa1]; u8 b0 : 1; u8 b1 : 1; u8 b2 : 1; u8 b3 : 1; u8 b4 : 1; } G;
typedef struct { u8 pad[0xc]; void (*cb)(s32); } C;

extern void Msg_CopyRecord(u16 a, U *u);
extern u8 *func_020e89a0(void);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern u32 Obj_CreateMessageWindow(T *t, U *u);
extern s32 func_02053d0c(u32 h);
extern void func_02053e70(u32 h, s32 a, s32 b);
extern void func_02053cdc(u32 h, s32 v);
extern void func_020880d8(s32, s32);
extern void func_020880bc(s32, s32);
extern void Obj_RequestOpenById(u32 h);
extern s32 Obj_GetStateById(u32 h);
extern s32 Obj_GetChoiceIndexById(u32 h);
extern void func_0208a55c(s32, s32, s32);
extern void Obj_CloseAndDestroy(void *self, u32 *h, s32 v);

static inline void set_en(void)
{
    *(volatile u16 *)0x4000304 |= 0x8000;
}

s32 Auction_ShowRoundExitChoiceMessage(C *self, s32 id, s32 unused)
{
    s32 r = 0;
    s32 k;
    G *g;
    U u;
    T t;
    u32 h;

    g = (G *)func_020e89a0();
    Msg_CopyRecord((u16)id, &u);
    MI_CpuFill8(&t, 0, 0x24);
    t.c = 0;
    t.f3 = 1;
    t.f0 = 0;
    t.f1 = 0;
    t.f6 = 1;
    t.d = 0;
    t.b = 0;
    t.h = 0;
    t.i = 1;
    t.a = 1;
    t.e = 0x7fff;
    t.f = 0x7fff;
    h = Obj_CreateMessageWindow(&t, &u);
    if (!g->b4) {
        func_02053e70(h, func_02053d0c(h), 1);
    }
    func_02053cdc(h, 0x1f);
    func_020880d8(2, 0);
    Obj_RequestOpenById(h);
    k = 1;
w1:
    if (Obj_GetStateById(h) != 2) {
        self->cb(k);
        goto w1;
    }
    *(volatile u16 *)0x4000304 &= ~0x8000;
    k = 1;
w2:
    if (Obj_GetStateById(h) == 7) {
        k = Obj_GetChoiceIndexById(h);
        if (k == func_02053d0c(h)) r = 1;
    } else if (Obj_GetStateById(h) != 9) {
        self->cb(k);
        goto w2;
    }
    k = 0;
    if (r != 0) {
        func_0208a55c(1, 0, 0);
        self->cb(1);
    } else {
        set_en();
        func_020880bc(2, 0);
        func_02053cdc(h, 0);
    }
    Obj_CloseAndDestroy(self, &h, 0);
    return r;
}
