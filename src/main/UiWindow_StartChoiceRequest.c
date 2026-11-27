#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_lifetimes off

typedef struct {
    u8 p0[0x78];
    u32 f78_0 : 7;
    u32 f78_7 : 1;
    u32 f78_r : 24;
    u32 f7c;
    u8 p1[0x23];
    u8 fa3;
    s32 fa4;
    u32 fa8_0 : 6;
    u32 fa8_6 : 1;
    u32 fa8_r : 25;
    u8 pac[0x4c];
    u16 ff8;
    u8 pfa[6];
    s32 f100;
} O;

typedef struct {
    u8 n;
    u8 pad[3];
    u32 a[0x100];
    u8 rest[0x10c];
} Buf;

typedef struct {
    u32 a;
    u16 id;
    u16 pad;
    u32 b;
} W;

typedef struct {
    u32 cmd;
    u32 idx;
    void *buf;
} Req;

extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern void UiObj_CallHandler(u32 a, Req *r);
extern void Msg_GetString(u16 a, u32 *b, void *c);
extern s32 Obj_CreateListWindow(void *a, void *b);
extern void Obj_RequestOpenById(void);
extern void Obj_DisableChoiceById(s32 h, s32 i);
extern void UiObj_ShowTree(void *o);

void UiWindow_StartChoiceRequest(O *o)
{
    Buf s;
    Req q;
    u8 mask[16];
    W w;
    s32 i;
    MI_CpuFill8(&s, 0, 0x510);
    s.n = o->ff8;
    q.cmd = 0xe;
    q.buf = &w.id;
    MI_CpuFill8(mask, 0, 0x10);
    i = 0;
    goto c1;
b1:
    q.idx = i;
    MI_CpuFill8(&w.id, 0, 8);
    UiObj_CallHandler(o->f7c, &q);
    Msg_GetString(w.id, &s.a[i], &w);
    if (w.a != 0) {
        *(u32 *)s.rest = w.a;
    }
    if (w.b != 0) {
        mask[i / 8] |= 1 << (i % 8);
    }
    i++;
c1:
    if (i < o->ff8) {
        goto b1;
    }
    o->f100 = Obj_CreateListWindow(o->pac, &s);
    Obj_RequestOpenById();
    i = 0;
    goto c2;
b2:
    if (mask[i / 8] & (1 << (i % 8))) {
        Obj_DisableChoiceById(o->f100, i & 0xff);
    }
    i++;
c2:
    if (i < o->ff8) {
        goto b2;
    }
    o->fa3 = 1;
    o->fa4 = 0;
    o->fa8_6 = 0;
    if (o != 0) {
        o->f78_7 = 0;
    }
    UiObj_ShowTree(o);
}
