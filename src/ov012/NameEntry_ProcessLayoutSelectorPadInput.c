#include "types.h"

typedef struct O {
    u8 pad0[0x85];
    u8 b85;
    u8 pad1[2];
    s32 w88;
    s32 f0 : 1;
    s32 fpad : 31;
    u32 w90;
} O;

extern u32 Pad_GetPressed(void);
extern u32 Pad_GetRepeat(void);
extern s32 UiObj_CallHandler(u32, s32 *);

void NameEntry_ProcessLayoutSelectorPadInput(O *o)
{
    s32 m[3];
    u32 a = Pad_GetPressed();
    u32 b = Pad_GetRepeat();
    s32 sel = -1;
    if (o->f0) return;
    if (o->w88 == -1) return;
    if (a & 0x40) {
        m[0] = 0x14;
        m[1] = 1;
        m[2] = o->w88;
        if (UiObj_CallHandler(o->w90, m) != 0) return;
    } else if (b & 0x80) {
        m[0] = 0x14;
        m[1] = 0x10000 - sel;
        m[2] = o->w88;
        if (UiObj_CallHandler(o->w90, m) != 0) return;
    } else if (b & 0x20) {
        if (o->b85 == 0) {
            if (a & 0x20) sel = 0x10000001;
        } else {
            sel = 0x10000001;
        }
    } else if (b & 0x10) {
        if (o->b85 == 2) {
            if (a & 0x10) sel = 0x10000002;
        } else {
            sel = 0x10000002;
        }
    }
    if (sel == -1) return;
    m[1] = sel;
    m[0] = 0x12;
    UiObj_CallHandler(o->w90, m);
}
