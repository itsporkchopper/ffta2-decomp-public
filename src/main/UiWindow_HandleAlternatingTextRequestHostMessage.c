#include "types.h"

typedef union Fl {
    struct { u32 a : 1; u32 b : 1; u32 pad1 : 1; u32 c : 1; } x;
    u32 raw;
} Fl;

typedef struct Obj {
    u8 pad0[0x7c];
    u16 f7c;
    u8 f7e;
    u8 pad7f;
    s32 f80;
    s32 f84;
} Obj;

typedef struct Gl {
    u8 pad[0x1c];
    Obj *f1c;
} Gl;

typedef struct Spec {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fc;
    s16 f10;
    s16 f12;
    u8 f14;
    u8 f15;
    s32 f18;
    s32 f1c;
    Fl f20;
    u16 f24;
    Obj *f28;
} Spec;

extern Gl gUiWindows;

extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern s32 UiWindow_CreateTextRequest(Spec *s);
extern void UiObj_SetRect(Obj *o, s32 a, s32 b, s32 c, s32 d);
extern void UiObj_ShowTree(Obj *o);
extern void UiObj_Destroy(s32 h);
extern s32 Stub_ReturnZero(Obj *o, s32 a);

s32 UiWindow_HandleAlternatingTextRequestHostMessage(Obj *self, s32 *msg)
{
    Spec s;

    switch (*msg) {
    case 1:
        gUiWindows.f1c = self;
        self->f7c = 0xffff;
        s.f24 = self->f7c;
        s.f28 = self;
        MI_CpuFill8(&s, 0, 0x24);
        s.f1c = 1;
        s.fc = 0;
        s.f18 = 0;
        s.f1c = 1;
        s.f10 = 0x7fff;
        s.f4 = 0;
        s.f8 = 0;
        s.f0 = 0;
        s.f14 = 0xfc;
        s.f15 = 0x18;
        s.f20.x.c = 1;
        s.f20.x.a = 0;
        s.f20.raw |= 3;
        s.f12 = 0xc;
        self->f80 = UiWindow_CreateTextRequest(&s);
        self->f84 = UiWindow_CreateTextRequest(&s);
        self->f7e = 0xff;
        UiObj_SetRect(self, 0, 0, 0x100, 0xc0);
        UiObj_ShowTree(self);
        break;
    case 2:
        UiObj_Destroy(self->f80);
        self->f80 = 0;
        UiObj_Destroy(self->f84);
        self->f84 = 0;
        self->f7e = 0xff;
        gUiWindows.f1c = 0;
        break;
    default:
        return Stub_ReturnZero(self, 0);
    }
    return 0;
}
