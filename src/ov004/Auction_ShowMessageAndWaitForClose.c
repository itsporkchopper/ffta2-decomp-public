#include "types.h"

typedef struct {
    u32 a;
    u32 b;
    u32 c;
    u32 d;
} U;

typedef struct {
    u32 a;
    u32 b;
    u32 c;
    u32 d;
    u16 e;
    u16 f;
    u32 pad;
    u32 g;
    u32 h;
    u32 f0 : 1;
    u32 f1 : 1;
    u32 f2 : 1;
    u32 f3 : 1;
    u32 f4 : 1;
    u32 f5 : 1;
} T;

extern void Msg_CopyRecord(u16 a, U *u);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern u32 Obj_CreateMessageWindow(T *t, U *u);
extern void Obj_SetWindowFrameColorPreset(u32 h, s32 v);
extern void Obj_RequestOpenById(u32 h);
extern void Obj_CloseAndDestroy(void *self, u32 *h, s32 v);
#pragma opt_propagation off

void Auction_ShowMessageAndWaitForClose(void *self, s32 id, s32 c)
{
    U u;
    T t;
    u32 h;
    s32 k;

    Msg_CopyRecord((u16)id, &u);
    MI_CpuFill8(&t, 0, 0x24);
    t.a = 1;
    t.c = 0;
    t.f3 = 1;
    t.h = 1;
    t.d = 0;
    t.g = 0;
    t.e = 0x7fff;
    t.b = 0;
    t.f = 0x7fff;
    if (c != -999) t.f = c;
    t.f0 = 0;
    t.f1 = 0;
    t.f3 = 0;
    k = 1;
    t.a = k;
    t.d = 2;
    t.c = k;
    t.f5 = 1;
    h = Obj_CreateMessageWindow(&t, &u);
    Obj_SetWindowFrameColorPreset(h, 0);
    Obj_RequestOpenById(h);
    Obj_CloseAndDestroy(self, &h, k);
}
