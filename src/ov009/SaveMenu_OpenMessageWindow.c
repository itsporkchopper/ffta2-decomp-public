#include "types.h"

typedef struct { u8 pad[0xc]; void (*cb)(s32); } C;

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
} T;

typedef struct { u32 w[4]; } U;

extern void Msg_CopyRecord(u16 a, U *u);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern u32 Obj_CreateMessageWindow(T *t, U *u);
extern void Obj_RequestOpenById(u32 h);
extern s32 Obj_GetStateById(u32 h);

u32 SaveMenu_OpenMessageWindow(C *self, u32 id, s16 c)
{
    U u;
    T t;
    u32 h;
    s32 one = 1;
    s32 zero = 0;

    Msg_CopyRecord((u16)id, &u);
    MI_CpuFill8(&t, 0, 0x24);
    t.a = 1;
    t.g = 0;
    t.f3 = 1;
    t.e = 0x7fff;
    t.f = c;
    t.f0 = 0;
    t.f1 = 0;
    t.f3 = 1;
    t.d = 0;
    t.h = 1;
    t.b = 0;
    t.a = 1;
    t.g = 0;
    t.c = 1;
    h = Obj_CreateMessageWindow(&t, &u);
    Obj_RequestOpenById(h);
    for (;;) {
        if (Obj_GetStateById(h) == 2) break;
        self->cb(1);
    }
    return h;
}
