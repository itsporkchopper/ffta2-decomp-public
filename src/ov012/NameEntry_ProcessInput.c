#include "types.h"

typedef struct { u8 pad[0x94]; s16 h94; s16 h96; } D;
typedef struct {
    u8 pad[0x87];
    u8 f87;
    u8 f88;
    u8 pad2[0x98 - 0x89];
    u32 f98;
    D *f9c;
    u8 pad3[0xa4 - 0xa0];
    s32 fa4;
    s32 fa8;
    s32 fac;
    s32 fb0;
} A;
typedef struct {
    u8 pad[0x84];
    u8 f84;
    u8 pad2[3];
    u8 f88;
    u8 pad3[0x98 - 0x89];
    u8 f98[0x1e4 - 0x98];
    A *a;
    u32 pad4;
    void *p1ec;
    void *p1f0;
    void *p1f4;
} O;

extern u32 Pad_GetPressed(void);
extern u32 Touch_GetFlags(void);
extern s32 Touch_GetPos(u8 *, u8 *);
extern s32 HitRects_FindAt(void *, u32, u32, u32);
extern s32 HitRects_HasOtherHitAt(void *, u32, u32);
extern void Touch_SuppressRelease(void);
extern void UiObj_SendControlEvent(A *, u32, s32);
extern void NameEntry_HandleLayoutSelectionRequest(O *, u32, u32);
extern void NameEntry_DispatchInputCommand(O *, u32);
extern void NameEntry_UpdateTextSlotSelection(void *, s32);
extern void NameEntry_SetInputFocus(O *, u32, s32);
extern void NameEntry_ProcessKeyboardInput(void *);
extern void NameEntry_ProcessLayoutSelectorPadInput(void *);
extern void NameEntry_ProcessActionPadInput(void *);

void NameEntry_ProcessInput(O *o)
{
    A *a = o->a;
    u32 keys;
    s32 r8;
    u8 x, y;
    s32 r4, r0;

    if (o->f84 != 2) return;
    keys = Pad_GetPressed();
    if (Touch_GetFlags() & 4) {
        if (Touch_GetPos(&x, &y) != 0) {
            r4 = HitRects_FindAt(o->f98, x, y, 4);
            r0 = HitRects_HasOtherHitAt(o->f98, x, y);
            if (r4 != -1 && r0 == 0) {
                switch (r4) {
                case 0:
                case 1:
                case 2:
                    NameEntry_HandleLayoutSelectionRequest(o, 0x10000005, r4);
                    return;
                case 4:
                    NameEntry_DispatchInputCommand(o, 0x10000000);
                    Touch_SuppressRelease();
                    return;
                case 3:
                    NameEntry_DispatchInputCommand(o, 0x0fffffff);
                    return;
                default:
                    NameEntry_UpdateTextSlotSelection(o->p1f4, r4 - 5);
                    return;
                }
            }
            if (a != 0) {
                s32 in;
                s32 qy = y;
                s32 x0;
                s32 qx = x;
                s32 nx;
                u32 fl;
                x0 = a->fa4;
                if (qx < x0 || qx > a->fac) in = 0;
                else if (qy < a->fa8 || qy > a->fb0) in = 0;
                else in = 1;
                if (in != 0) {
                    D *d = a->f9c;
                    r8 = (qy - a->fa8) / d->h96;
                    r4 = (qx - x0) / d->h94;
                    if (r8 > a->f87 - 1) r8 = a->f87 - 1;
                    fl = a->f98 | 4;
                    nx = a->f88 - 1;
                    if (r4 > nx) r4 = nx;
                    a->f98 = fl;
                    UiObj_SendControlEvent(a, 0x8000, r8 * a->f88 + r4);
                    UiObj_SendControlEvent(a, 0x8001, r8 * a->f88 + r4);
                    NameEntry_SetInputFocus(o, 0, (u32)r8 | ((u32)r4 << 16));
                    return;
                }
            }
        }
    }
    if (keys & 0x400) {
        NameEntry_DispatchInputCommand(o, 0x10000000);
    } else if (keys & 2) {
        NameEntry_DispatchInputCommand(o, 0x0fffffff);
    } else if (keys & 0x200) {
        NameEntry_DispatchInputCommand(o, 0x10000001);
    } else if (keys & 0x100) {
        NameEntry_DispatchInputCommand(o, 0x10000002);
    } else {
        switch (o->f88) {
        case 0:
            NameEntry_ProcessKeyboardInput(o->a);
            break;
        case 1:
            NameEntry_ProcessLayoutSelectorPadInput(o->p1ec);
            break;
        case 2:
            NameEntry_ProcessActionPadInput(o->p1f0);
            break;
        case 3:
            NameEntry_UpdateTextSlotSelection(o->p1f4, -1);
            break;
        }
    }
}
