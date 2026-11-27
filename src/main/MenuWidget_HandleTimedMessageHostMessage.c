#include "types.h"
typedef struct { u16 a, b, c, d; } Q;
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
    u8 f85;
    u16 f86;
    u8 f88;
    u8 f89;
    Q q[2];
    u8 pad9a[2];
    void *f9c;
} O;
typedef struct { u16 h0; u16 pad; s32 b0 : 1; s32 b1 : 1; } P2;
typedef struct { u8 b0; u8 pad[3]; P2 *q; } P1;
typedef struct { s32 type; P1 *f4; } Msg;
typedef struct {
    u32 f0;
    u16 f4;
    u16 pad6;
    u32 f8;
    u32 fc;
    u8 f10;
    u8 pad11[3];
    u32 fl0 : 1;
    u32 fl1 : 1;
    u32 fl2 : 1;
    u32 pad14b : 29;
    u32 f18;
    u32 f1c;
    u16 f20;
    u16 pad22;
    u32 pad24;
    void *f28;
    O *f2c;
} W;
typedef struct { u8 a; u8 b; u8 pad[2]; s32 c; } X;
extern void MenuWidget_SetTimedMessageHostPreset(O *, s32);
extern void MI_CpuFill8(void *, u32, u32);
extern s32 Battle_FindUnitByTemplate(s32);
extern void *UiWindow_CreateLoadedMessageRequest(void *);
extern void UiObj_SetRect(O *, s32, s32, s32, s32);
extern void UiObj_ShowTree(O *);
extern void UiWindow_OpenRequest(void *);
extern s32 UiWindow_IsRequestReadyToAdvance(void *);
extern s32 UiWindow_IsRequestComplete(void *);
extern void UiObj_HideTree(O *);
extern u32 Pad_GetPressed(void);
extern u32 Touch_GetFlags(void);
extern s32 Touch_GetPos(u8 *, u8 *);
extern void UiWindow_DestroyRequest(void *);
extern s32 Stub_ReturnZero(O *, s32);

s32 MenuWidget_HandleTimedMessageHostMessage(O *o, Msg *m)
{
    u8 pr[2];
    X x;
    W w;
    switch (m->type) {
    case 1: {
        P1 *p = m->f4;
        o->state = 0;
        *(u32 *)((u8 *)o + 0x80) = 0;
        MenuWidget_SetTimedMessageHostPreset(o, p->b0);
        if (p->q != 0) {
            if (o->f84 == 2) o->q[0].a = p->q->h0;
        }
        MI_CpuFill8(&w, 0, 0x30);
        MI_CpuFill8(&w, 0, 0x18);
        w.f0 = 1;
        w.f4 = 0x12;
        w.f8 = 1;
        w.fl0 = 1;
        w.fc = 1;
        w.f10 = 0xf8;
        if (p->q != 0) {
            if (p->q->b0) w.fl1 = 1;
            if (p->q->b1) w.fl2 = 1;
        }
        w.f20 = o->q[0].a;
        w.f2c = o;
        x.a = 1;
        x.b = 1;
        x.c = Battle_FindUnitByTemplate(0x19);
        w.f28 = &x;
        o->f9c = UiWindow_CreateLoadedMessageRequest(&w);
        UiObj_SetRect(o, 0, 0, 0x100, 0xc0);
        UiObj_ShowTree(o);
        break;
    }
    case 3:
        UiWindow_OpenRequest(o->f9c);
        break;
    case 8:
        if (!o->f80_0) {
            if (UiWindow_IsRequestReadyToAdvance(o->f9c) != 0) o->f80_0 = 1;
        }
        if (o->f80_3) break;
        if (o->f80_1) {
            if (UiWindow_IsRequestComplete(o->f9c) != 0) {
                UiObj_HideTree(o);
                o->f80_1 = 0;
            }
            break;
        } else {
            s32 r;
            Q *q;
            u32 k;
            if (o->f86 < 0xffff) o->f86 = o->f86 + 1;
            if (o->f85 != 0) break;
            r = 0;
            q = &o->q[o->f88];
            if (q->b != 0) {
                if (o->f86 >= q->b) r = 1;
            }
            if (q->d != 0) {
                if (o->f86 >= q->c) {
                    k = Pad_GetPressed();
                    if (Touch_GetFlags() & 2) {
                        if (Touch_GetPos(&pr[1], &pr[0]) != 0) k = q->d;
                    }
                    if (k & q->d) r = 2;
                }
            }
            if (r != 0) o->f85 = r;
            break;
        }
    case 6:
        UiWindow_DestroyRequest(o->f9c);
        o->f80_3 = 1;
        break;
    default:
        return Stub_ReturnZero(o, 0);
    }
    return 0;
}
