#include "types.h"

typedef struct {
    u8 f0;
    u8 f1;
    u16 f2;
    u16 f4;
    u16 f6;
    u8 *f8;
} E;

typedef struct {
    u8 f0;
    u8 pad1;
    u8 f2;
    u8 pad2[0xa];
    u8 fd;
    u8 pad3[0x402];
    E e[1];
} G;

typedef struct {
    u32 f0;
    u32 f4;
    G *f8;
} H;

typedef struct {
    u8 pad[0x9c];
    s32 f9c;
} S;

extern H gMenuWidgetGridContentFlowObject;
extern u16 Pad_GetPressed(void);
extern u16 Pad_GetRepeat(void);
extern s32 MenuWidget_CanStepCompositeListSelection(S *);
extern u32 MenuWidget_GetListPresetVisibleRowCount(u8);
extern void MenuWidget_MapTouchHitToPadInput(s32, u16 *, u16 *, s32);

s32 MenuWidget_StepCompositeListSelection(S *s)
{
    u16 a[2];
    E *e;
    s32 n;
    u32 c;
    s32 v;
    a[1] = Pad_GetPressed();
    a[0] = Pad_GetRepeat();
    if (MenuWidget_CanStepCompositeListSelection(s) == 0) return -1;
    e = &gMenuWidgetGridContentFlowObject.f8->e[gMenuWidgetGridContentFlowObject.f8->fd];
    n = MenuWidget_GetListPresetVisibleRowCount(gMenuWidgetGridContentFlowObject.f8->f2);
    MenuWidget_MapTouchHitToPadInput(s->f9c, &a[1], &a[0], 0x100);
    if (a[0] & 0x200) {
        if (e->f6 == 0) {
            if (a[1] & 0x200) {
                e->f6 = e->f2 - 1;
                e->f4 = e->f2 - n;
            } else {
                return -1;
            }
        } else {
            e->f6 = e->f6 - 1;
            if (e->f6 < e->f4) e->f4 = e->f6;
        }
    } else if (a[0] & 0x100) {
        if (e->f6 == e->f2 - 1) {
            if (a[1] & 0x100) {
                e->f6 = 0;
                e->f4 = 0;
            } else {
                return -1;
            }
        } else {
            e->f6 = e->f6 + 1;
            if (e->f6 >= e->f4 + n) e->f4 = e->f6 - (n - 1);
        }
    } else {
        return -1;
    }
    c = e->f6;
    switch (gMenuWidgetGridContentFlowObject.f8->f2) {
    case 0:
    case 4:
    case 5:
        v = e->f8[c];
        break;
    default:
        v = ((u16 *)e->f8)[c];
    }
    e->f1 = c - e->f4;
    return (s16)v;
}
