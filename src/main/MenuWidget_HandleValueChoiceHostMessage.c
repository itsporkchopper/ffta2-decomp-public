#include "types.h"

typedef struct { u8 a, b; } E;
typedef struct {
    u8 pad[0x7c];
    u8 f7c;
    u8 pad7d[3];
    s32 f80_0 : 1;
    s32 f80_1 : 1;
    s32 f80_2 : 1;
    s32 f80_3 : 1;
    s32 f80_rest : 28;
    u8 f84;
    u8 pad85[3];
    E *f88;
    void *f8c;
} O;
typedef struct { s32 f0; s32 f4; void *f8; } Msg;
typedef struct { u8 f0; u8 pad[3]; E *f4; } Arg;
typedef struct {
    u8 pad0[4];
    s32 f4, f8, fc, f10;
    s16 f14, f16;
    u8 pad18[2];
    u8 f1a, f1b;
    u8 pad1c[4];
    s32 f20, f24;
    u8 f28;
    u8 pad29[0xf];
    u8 f38;
    u8 pad39[0x13];
    s16 f4c;
    u8 pad4e[2];
    void *f50;
} W;

extern void MI_CpuFill8(void *, s32, s32);
extern s32 UiWindow_FindChoiceIndexByValue(E *, s32);
extern void *UiWindow_CreateChoiceRequest(void *);
extern void UiObj_SetRect(void *, s32, s32, s32, s32);
extern void UiObj_ShowTree(void *);
extern void UiWindow_OpenRequest(void *);
extern void UiWindow_SetRequestChoiceEnabled(void *, u32, s32);
extern s32 UiWindow_IsRequestReadyToAdvance(void *);
extern s32 UiWindow_IsRequestComplete(void *);
extern void UiObj_HideTree(void *);
extern void UiWindow_DestroyRequest(void *);
extern s32 Stub_ReturnZero(void *, s32);

#pragma opt_strength_reduction off
s32 MenuWidget_HandleValueChoiceHostMessage(O *o, Msg *m)
{
    W w;
    Arg *a;
    s32 i;
    s32 n;
    switch (m->f0) {
    case 1:
        a = (Arg *)m->f4;
        o->f7c = 1;
        *(s32 *)((u8 *)o + 0x80) = 0;
        o->f84 = 0;
        o->f88 = a->f4;
        MI_CpuFill8(&w, 0, 0x54);
        w.f4c = o->f88->a;
        w.f50 = o;
        MI_CpuFill8(&w, 0, 0x4c);
        w.f20 = 0;
        w.f24 = 0;
        w.f4 = 1;
        w.f8 = 2;
        w.fc = 2;
        w.f38 = 0x48;
        w.f16 = -6;
        w.f10 = 0;
        w.f14 = 0;
        w.f1a = o->f88->a;
        w.f20 = 9;
        w.f24 = 0xc;
        w.f28 = 5;
        n = UiWindow_FindChoiceIndexByValue(o->f88, a->f0);
        if (n == -1) n = 0;
        w.f1b = n;
        o->f8c = UiWindow_CreateChoiceRequest(&w);
        UiObj_SetRect(o, 0, 0, 0x100, 0xc0);
        UiObj_ShowTree(o);
        break;
    case 3:
        UiWindow_OpenRequest(o->f8c);
        i = 0;
        goto c3;
    b3:
        UiWindow_SetRequestChoiceEnabled(o->f8c, (u16)i, o->f88[i].b);
        i++;
    c3:
        if (i < o->f88->a) goto b3;
        break;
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
    case 14: {
        u16 *out;
        E *p = o->f88;
        E *q = &p[m->f4];
        out = (u16 *)m->f8;
        *out = q[1].a + 0x42af;
        if (m->f4 == 2) {
            if (o->f88[m->f4].b == 0) *out = 0x42b6;
        }
        break;
    }
    case 16:
        if (o->f84 == 0) {
            if (o->f88[m->f4].b != 0) o->f84 = 1;
        }
        break;
    case 17:
        if (o->f84 == 0) o->f84 = 2;
        break;
    case 6:
        UiWindow_DestroyRequest(o->f8c);
        o->f80_3 = 1;
        break;
    case 0: case 2: case 4: case 5: case 7: case 9: case 10: case 11: case 12: case 13: case 15:
    default:
        return Stub_ReturnZero(o, 0);
    }
    return 0;
}
