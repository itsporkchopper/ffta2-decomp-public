#include "types.h"

typedef struct {
    s32 f0, f4, f8, fc;
    s16 f10, f12;
    s32 f14, f18, f1c;
    u32 b0 : 1;
    u32 b1 : 1;
    u32 b2 : 1;
    u32 b3 : 1;
} S;
typedef struct { u8 p[0xc]; void (*cb)(s32); } Self;
extern u8 gWirelessMessageToggleStorage;
extern u8 gWirelessMessageToggleCounter;

extern void Msg_CopyRecord(u16 a, void *b);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern s32 Obj_CreateMessageWindow(S *a, void *b);
extern void Obj_SetWindowFrameColorPreset(s32 a, s32 b);
extern void Obj_RequestOpenById(s32 a);
extern s32 Obj_GetStateById(s32 a);

s32 Wireless_OpenMessageWindow(Self *self, u32 id)
{
    u8 buf[0x10];
    S s;
    s32 h;
    Msg_CopyRecord(id, buf);
    MI_CpuFill8(&s, 0, 0x24);
    s.f8 = 1;
    s.b3 = 1;
    s.b0 = 0;
    s.b1 = 0;
s.f18 = 0;
s.f1c = 1;
s.f10 = 0x7fff; s.f12 = 0x7fff;
s.fc = 2;
s.f4 = 0;
s.f0 = 1;
s.f8 = 1;
    h = Obj_CreateMessageWindow(&s, buf);
    Obj_SetWindowFrameColorPreset(h, 0);
    Obj_RequestOpenById(h);
    for (;;) {
        if (Obj_GetStateById(h) == 2) break;
        self->cb(1);
    }
    gWirelessMessageToggleStorage = 1;
    gWirelessMessageToggleCounter = 0;
    return h;
}
