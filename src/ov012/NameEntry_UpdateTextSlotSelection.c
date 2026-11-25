#include "types.h"

typedef struct O {
    u8 pad0[0x86];
    u8 b86;
    u8 b87;
    s32 w88;
    s32 f0 : 1;
    s32 fpad : 31;
    u8 pad1[0xb8 - 0x90];
    u32 wb8;
} O;

extern u32 Pad_GetPressed(void);
extern u32 Pad_GetRepeat(void);
extern s32 UiObj_CallHandler(u32, s32 *);
extern void Sound_PlayMenuEffect(u32);

void NameEntry_UpdateTextSlotSelection(O *o, s32 x)
{
    s32 m[3];
    u32 a = Pad_GetPressed();
    u32 b = Pad_GetRepeat();
    s32 sel = -1;
    if (o->f0) return;
    if (x != -1) {
        o->b87 = x;
        sel = 0x10000006;
    } else {
        if (o->w88 == -1) return;
        if (b & 0x40) {
            m[0] = 0x14;
            m[1] = 3;
            m[2] = o->w88;
            if (UiObj_CallHandler(o->wb8, m) != 0) return;
        } else if (a & 0x80) {
            m[0] = 0x14;
            m[1] = 0x10003;
            m[2] = o->w88;
            if (UiObj_CallHandler(o->wb8, m) != 0) return;
        } else if (b & 0x20) {
            if (o->b87 == 0) {
                if (a & 0x20) {
                    o->b87 = o->b86 - 1;
                    sel = 0x10000003;
                }
            } else {
                o->b87 = o->b87 - 1;
                sel = 0x10000003;
            }
        } else if (b & 0x10) {
            if (o->b87 == o->b86 - 1) {
                if (a & 0x10) {
                    o->b87 = 0;
                    sel = 0x10000004;
                }
            } else {
                o->b87 = o->b87 + 1;
                sel = 0x10000004;
            }
        }
    }
    if (sel == -1) return;
    o->w88 = o->b87;
    m[1] = sel;
    m[0] = 0x12;
    UiObj_CallHandler(o->wb8, m);
    m[0] = 0x13;
    m[1] = 3;
    m[2] = o->w88;
    UiObj_CallHandler(o->wb8, m);
    Sound_PlayMenuEffect(8);
}
