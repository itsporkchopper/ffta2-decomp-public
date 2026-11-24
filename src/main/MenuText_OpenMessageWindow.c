#include "types.h"

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
    s16 f10;
    s16 f12;
    u32 f14;
    u32 f18;
    u32 f1c;
    u32 b0 : 1;
    u32 b1 : 2;
    u32 b3 : 1;
    u32 b4 : 1;
    u32 b5 : 1;
    u32 b6 : 1;
    u32 b7 : 1;
    u32 b8 : 1;
} T;

typedef struct { u32 w[4]; } Q;

extern void MI_CpuFill8(void *, u32, u32);
extern void Sound_PlayMenuEffect(s32);
extern void Msg_CopyRecord(u32, void *);
extern u32 Obj_CreateMessageWindow(void *, void *);
extern void Obj_RequestOpenById(void);

u32 MenuText_OpenMessageWindow(u32 a, u32 b, s32 c, u32 d)
{
    T t;
    Q q;
    u32 r;
    MI_CpuFill8(&t, 0, 0x24);
    t.f0 = 1;
    t.f4 = 0;
    t.fc = 0;
    t.f1c = 1;
    t.f10 = 0x7fff;
    t.f12 = 0x7fff;
    t.f0 = 1;
    t.f8 = 1;
    t.b3 = 1;
    t.b3 = 0;
    t.b5 = 1;
    t.b6 = 0;
    t.b8 = 1;
    t.f18 = d;
    if (c != 0) {
        t.b0 = 1;
        if (c > 0) Sound_PlayMenuEffect(c);
    }
    Msg_CopyRecord((u16)a, &q);
    r = Obj_CreateMessageWindow(&t, &q);
    Obj_RequestOpenById();
    return r;
}
