#include "types.h"

typedef struct O {
    u8 pad0[0x88];
    s32 w88;
    u8 pad1[4];
    s32 f0 : 1;
    s32 fpad : 31;
    u32 w94;
} O;

extern u32 Pad_GetPressed(void);
extern u32 Pad_GetRepeat(void);
extern s32 UiObj_CallHandler(u32, s32 *);
extern void NameEntry_SetActionFocus(O *, s32);
extern void Sound_PlayMenuEffect(u32);

void NameEntry_ProcessActionPadInput(O *o)
{
    s32 m[3];
    u32 a = Pad_GetPressed();
    u32 b = Pad_GetRepeat();
    s32 sel = -1;
    if (o->f0) return;
    if (o->w88 == -1) return;
    if (a & 1) {
        switch (o->w88) {
        case 0:
            m[0] = 0x12;
            m[1] = sel - 0xf0000000;
            UiObj_CallHandler(o->w94, m);
            break;
        case 1:
            m[0] = 0x12;
            m[1] = 0x10000000;
            UiObj_CallHandler(o->w94, m);
            break;
        }
    } else if (b & 0x20) {
        m[0] = 0x14;
        m[1] = 0x20002;
        m[2] = o->w88;
        if (UiObj_CallHandler(o->w94, m) != 0) return;
    } else if (a & 0x10) {
        m[0] = 0x14;
        m[1] = 0x30002;
        m[2] = o->w88;
        if (UiObj_CallHandler(o->w94, m) != 0) return;
    } else if (b & 0x40) {
        if (o->w88 == 0) {
            m[0] = 0x14;
            m[1] = 2;
            m[2] = o->w88;
            if (UiObj_CallHandler(o->w94, m) != 0) return;
        } else {
            sel = o->w88 - 1;
        }
    } else if (b & 0x80) {
        if (o->w88 == 1) {
            if (a & 0x80) {
                m[0] = 0x14;
                m[1] = 0x10002;
                m[2] = o->w88;
                if (UiObj_CallHandler(o->w94, m) != 0) return;
            }
        } else {
            sel = o->w88 + 1;
        }
    }
    if (sel == -1) return;
    NameEntry_SetActionFocus(o, sel);
    m[0] = 0x13;
    m[2] = sel;
    m[1] = 2;
    UiObj_CallHandler(o->w94, m);
    Sound_PlayMenuEffect(8);
}
