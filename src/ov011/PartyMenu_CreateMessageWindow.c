#include "types.h"

typedef struct {
    u32 w0;
    u32 w4;
    u32 w8;
    u32 wc;
    s16 h10;
    s16 h12;
    u32 w14;
    u32 w18;
    u32 w1c;
    u32 f0 : 1;
    u32 f1 : 1;
    u32 f2 : 1;
    u32 f3 : 1;
    u32 f4 : 1;
    u32 f5 : 1;
    u32 f6 : 1;
} Req;

extern void MI_CpuFill8(void *, s32, s32);
extern void Msg_CopyRecord(s32, void *);
extern s32 func_02085774(s32);
extern s32 Obj_CreateMessageWindow(void *, void *);
extern void Obj_RequestOpenById(s32);

s32 PartyMenu_CreateMessageWindow(s32 a, s32 *out, u32 f, u32 flags, u32 e) {
    Req s;
    u32 buf[4];
    s32 r;
    MI_CpuFill8(buf, 0, 0x10);
    Msg_CopyRecord(a, buf);
    if (out != 0) {
        *out = func_02085774(a) != 0;
    }
    MI_CpuFill8(&s, 0, 0x24);
    s.w1c = 1;
    s.w4 = 0;
    s.f3 = 1;
    s.h10 = 0x7fff;
    s.w0 = 1;
    s.w4 = 0;
    s.w8 = 1;
    s.wc = 0;
    s.h12 = 0x10;
    s.w18 = e;
    if (flags & 4) {
        s.f5 = 1;
        s.f3 = 0;
    }
    if (out != 0) {
        s.f1 = 1;
        s.f0 = 1;
    }
    if (flags & 1) {
        s.f0 = 1;
    }
    if (flags & 2) {
        s.f1 = 1;
    }
    s.f6 = f;
    r = Obj_CreateMessageWindow(&s, buf);
    Obj_RequestOpenById(r);
    return r;
}
