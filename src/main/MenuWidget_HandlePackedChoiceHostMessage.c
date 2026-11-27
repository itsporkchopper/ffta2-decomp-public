#pragma opt_strength_reduction off
#include "types.h"
typedef struct { u8 p0; u8 p1; u8 f : 1; u8 b : 7; u8 p3; u16 h4; } E;
typedef struct {
    u8 pad0[0x7c];
    u8 state;
    u8 pad7d[3];
    s32 f80_0 : 1;
    s32 f80_1 : 1;
    s32 f80_2 : 1;
    s32 f80_3 : 1;
    u8 pad84[0x0];
    u8 f84;
    u8 pad85[3];
    E *f88;
    void *f8c;
    void *f90;
} O;
typedef struct { s32 type; s32 f4; s32 f8; } Msg;
typedef struct { u8 b0; u8 pad[3]; E *tab; void *f8; } P;
typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
    u32 f10;
    u16 f14;
    s16 f16;
    u8 pad18[2];
    u8 f1a;
    u8 f1b;
    u8 pad1c[4];
    u32 f20;
    u32 f24;
    u8 pad28[0x10];
    u8 f38;
    u8 pad39[0xf];
    u32 f48;
    u16 f4c;
    u16 pad4e;
    O *f50;
} W;
extern s32 SaveData_GetFlag(s32);
extern void MI_CpuFill8(void *, u32, u32);
extern s32 MenuWidget_FindPackedChoiceIndexByType(E *, u32);
extern void *UiWindow_CreateChoiceRequest(void *);
extern void UiObj_SetRect(O *, s32, s32, s32, s32);
extern void UiObj_ShowTree(O *);
extern void UiWindow_OpenRequest(void *);
extern void UiWindow_SetRequestChoiceEnabled(void *, u32, u32);
extern s32 UiWindow_IsRequestReadyToAdvance(void *);
extern s32 UiWindow_IsRequestComplete(void *);
extern void UiObj_HideTree(O *);
extern void MenuWidget_SetTimedMessageHostMessageId(void *, u32);
extern void Sound_PlayMenuEffect(s32);
extern void UiWindow_DestroyRequest(void *);
extern s32 Stub_ReturnZero(O *, s32);

static inline BOOL chk39(void) { return SaveData_GetFlag(0x39) != 0; }
s32 MenuWidget_HandlePackedChoiceHostMessage(O *o, Msg *m)
{
    W w;
    switch (m->type) {
    case 1: {
        P *p = (P *)m->f4;
        E *tab;
        s32 r;
        s32 z;
        s32 b;
        o->state = 1;
        *(u32 *)((u8 *)o + 0x80) = 0;
        o->f84 = 0;
        o->f88 = p->tab;
        tab = o->f88;
        w.f4c = *(u8 *)tab;
        w.f50 = o;
        MI_CpuFill8(&w, 0, 0x4c);
        z = 0;
        w.f20 = z;
        w.f24 = z;
        w.f4 = 1;
        w.f8 = 2;
        w.f38 = 0x48;
        w.f10 = z;
        w.fc = 2;
        w.f14 = z;
        w.f16 = -6;
        w.f1a = *(u8 *)o->f88;
        w.f1b = z;
        w.f20 = 8;
        if (SaveData_GetFlag(0x39) != 0 ? 1 : z) w.f48 |= 8;
        r = MenuWidget_FindPackedChoiceIndexByType(o->f88, p->b0);
        if (r == -1) r = 0;
        w.f1b = r;
        o->f8c = UiWindow_CreateChoiceRequest(&w);
        o->f90 = p->f8;
        UiObj_SetRect(o, 0, 0, 0x100, 0xc0);
        UiObj_ShowTree(o);
        break;
    }
    case 3: {
        s32 i;
        UiWindow_OpenRequest(o->f8c);
        i = 0;
        goto c3;
    b3:
        UiWindow_SetRequestChoiceEnabled(o->f8c, (u16)i, o->f88[i].f);
        i++;
    c3:
        if (i < *(u8 *)o->f88) goto b3;
        break;
    }
    case 8:
        if (!o->f80_0) {
            if (UiWindow_IsRequestReadyToAdvance(o->f8c) != 0) o->f80_0 = 1;
        }
        if (o->f80_1) {
            if (UiWindow_IsRequestComplete(o->f8c) != 0) {
                UiObj_HideTree(o);
                o->f80_1 = 0;
            }
        }
        break;
    case 14:
        *(u16 *)m->f8 = o->f88[m->f4].b + 0x4269;
        break;
    case 15:
        MenuWidget_SetTimedMessageHostMessageId(o->f90, o->f88[m->f4].h4);
        break;
    case 16:
        if (o->f88[m->f4].f) o->f84 = 1;
        break;
    case 17:
        if (!chk39()) {
            o->f84 = 2;
        } else {
            Sound_PlayMenuEffect(10);
        }
        break;
    case 6:
        UiWindow_DestroyRequest(o->f8c);
        o->f80_3 = 1;
        break;
    default:
        return Stub_ReturnZero(o, 0);
    }
    return 0;
}
