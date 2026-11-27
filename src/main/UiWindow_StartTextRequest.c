#include "types.h"
#pragma opt_strength_reduction off

typedef struct {
    u8 p0[0x78];
    u32 f78;
    u8 p1[0x27];
    u8 fa3;
    s32 fa4;
    u32 fa8;
    u8 pac[0x24];
    u8 fd0;
    u8 pd1;
    u16 fd2[1];
    u8 pd4[0x20];
    s32 ff4;
} O;

typedef struct {
    u8 n;
    u8 pad[3];
    u32 a[0x100];
    u8 rest[0x10c];
} Buf;

extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern void Msg_GetString(u16 a, u32 *b, void *c);
extern s32 Obj_CreateAutoSizedTextWindow(void *a, void *b);
extern void Obj_RequestOpenById(void);
extern void UiObj_ShowTree(void *o);

void UiWindow_StartTextRequest(O *o)
{
    Buf s;
    s32 i;
    MI_CpuFill8(&s, 0, 0x510);
    s.n = o->fd0;
    i = 0;
    goto cond;
body:
    Msg_GetString(o->fd2[i], &s.a[i], s.rest);
    i++;
cond:
    if (i < o->fd0) {
        goto body;
    }
    o->ff4 = Obj_CreateAutoSizedTextWindow(o->pac, &s);
    Obj_RequestOpenById();
    o->fa3 = 1;
    o->fa4 = 0;
    o->fa8 &= ~0x40;
    if (o != 0) {
        o->f78 &= ~0x80;
    }
    UiObj_ShowTree(o);
}
