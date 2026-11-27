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
} T;

typedef struct { u8 pad[0xc]; void (*cb)(s32); } C;

extern void Msg_CopyRecord(u16 a, U *u);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern u32 Obj_CreateMessageWindow(T *t, U *u);
extern void Obj_SetWindowFrameColorPreset(u32 h, s32 v);
extern void Obj_RequestOpenById(u32 h);
extern s32 Obj_GetStateById(u32 h);
extern u32 Pad_GetPressed(void);
extern u32 Touch_GetFlags(void);
extern s32 Touch_GetPos(u8 *a, u8 *b);
extern void Obj_CloseAndDestroy(void *self, u32 *h, s32 v);

void Auction_ShowMessageAndWaitForInput(C *self, s32 id)
{
    U u;
    T t;
    u32 h;
    u8 bytes[2];
    u32 r;

    Msg_CopyRecord((u16)id, &u);
    MI_CpuFill8(&t, 0, 0x24);
    t.f3 = 1;
    t.f0 = 0;
    t.f1 = 0;
    t.h = 1;
    t.g = 0;
    t.h = 1;
    t.e = 0x7fff;
    t.f = 0x7fff;
    t.b = 0;
    t.d = 2;
    t.a = 1;
    t.c = 1;
    h = Obj_CreateMessageWindow(&t, &u);
    Obj_SetWindowFrameColorPreset(h, 0);
    Obj_RequestOpenById(h);
    {
        s32 k = 1;
        for (;;) {
            if (Obj_GetStateById(h) == 2) break;
            self->cb(k);
        }
    }
    self->cb(0x1e);
    {
        s32 y = 1;
        s32 z = y;
        for (;;) {
            r = Pad_GetPressed();
            if (Touch_GetFlags() & 2) {
                if (Touch_GetPos(&bytes[1], &bytes[0])) r = y;
            }
            if (r & 3) break;
            self->cb(z);
        }
    }
    Obj_CloseAndDestroy(self, &h, 0);
}
