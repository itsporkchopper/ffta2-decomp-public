#include "types.h"

typedef struct {
    u32 a;
    u16 b;
    u32 c;
    u32 d;
    u8 e;
    u32 f0 : 1;
    u32 f1 : 1;
    u32 f2 : 1;
} T;

extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void Msg_CopyRecord(u32 a, void *b);
extern u32 Obj_CreateSideSlidingMessageWindow(void *a, void *b);

void Shop_CreateMessageWindow(u32 *out, u32 a)
{
    T t;
    u32 buf[4];
    MI_CpuFill8(&t, 0, 0x18);
    t.a = 1;
    t.c = 1;
    t.d = 1;
    t.e = 0xfa;
    t.b = 0x12;
    t.f0 = 1;
    t.f2 = 1;
    Msg_CopyRecord(a, buf);
    *out = Obj_CreateSideSlidingMessageWindow(&t, buf);
}
