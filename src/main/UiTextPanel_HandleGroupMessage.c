#include "types.h"

typedef struct Obj {
    u8 pad0[0x7c];
    u16 f7c[6];
    u32 pad88;
    s32 h[6];
} Obj;

typedef struct Gl {
    u8 pad[0x14];
    Obj *f14;
} Gl;

typedef struct Arg {
    s32 f0;
    s32 f4;
    s32 f8;
} Arg;

extern Gl gUiWindows;
extern s32 UiTextPanel_HandleMessage(Obj *o, void *m);

extern void UiObj_SetDrawPriority(Obj *o, s32 a);
extern s32 UiObj_Create(s32 a, s32 b, void *f, Arg *g);
extern void UiObj_SetRect(Obj *o, s32 a, s32 b, s32 c, s32 d);
extern void UiObj_ShowTree(Obj *o);
extern void UiObj_Destroy(s32 h);
extern s32 Stub_ReturnZero(Obj *o, s32 a);

s32 UiTextPanel_HandleGroupMessage(Obj *o, s32 *msg)
{
    Arg a;
    s32 i;

    switch (*msg) {
    case 1:
        gUiWindows.f14 = o;
        UiObj_SetDrawPriority(o, 0x5a);
        a.f4 = 0;
        a.f8 = 9;
        o->h[0] = UiObj_Create(0, 0x1d0, UiTextPanel_HandleMessage, &a);
        o->h[1] = UiObj_Create(0, 0x1d0, UiTextPanel_HandleMessage, &a);
        a.f4 = 0;
        a.f8 = 0xb;
        o->h[2] = UiObj_Create(0, 0x1d0, UiTextPanel_HandleMessage, &a);
        a.f4 = 1;
        a.f8 = 0xa;
        o->h[3] = UiObj_Create(0, 0x1d0, UiTextPanel_HandleMessage, &a);
        o->h[4] = UiObj_Create(0, 0x1d0, UiTextPanel_HandleMessage, &a);
        o->h[5] = UiObj_Create(0, 0x1d0, UiTextPanel_HandleMessage, &a);
        o->f7c[0] = 0;
        o->f7c[1] = 0;
        o->f7c[2] = 0;
        o->f7c[3] = 0;
        o->f7c[4] = 0;
        o->f7c[5] = 0;
        UiObj_SetRect(o, 0, 0, 0x100, 0xc0);
        UiObj_ShowTree(o);
        break;
    case 2:
        i = 0;
        goto cond;
    body:
        UiObj_Destroy(o->h[i]);
        o->h[i] = 0;
        i++;
    cond:
        if (i < 6) goto body;
        gUiWindows.f14 = 0;
        break;
    default:
        return Stub_ReturnZero(o, 0);
    }
    return 0;
}
