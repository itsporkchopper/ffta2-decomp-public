#include "types.h"

typedef struct Fl { s32 f0 : 1; s32 f1 : 1; s32 f2 : 1; } Fl;

extern u16 Pad_GetPressed(void);
extern u16 Pad_GetRepeat(void);
extern u32 Pad_GetHeld(void);
extern u32 Touch_GetFlags(void);
extern u32 UiTextPanel_GetTouchStateById(u32 a);
extern BOOL Touch_GetPos(u8 *a, u8 *b);
extern BOOL HitRects_HasOtherHitAt(u32 a, u32 b, u32 c);
extern s32 _s32_div_f(s32 a, s32 b);
extern void UiList_HandleInput(u8 *a, u32 b, u32 c, u32 d, u32 e);

void MenuWidget_HandleGridListInput(u8 *p)
{
    u16 k4;
    u16 k5;
    u8 *q;
    s32 col;
    u32 t;
    u32 r9;
    s32 row;
    u32 v;
    u8 b9;
    u8 b8;

    k4 = Pad_GetPressed();
    k5 = Pad_GetRepeat();
    v = Pad_GetHeld();
    t = Touch_GetFlags();
    q = *(u8 **)(p + 0x720);

    if (q == 0) {
        return;
    }
    if (((Fl *)(q + 0x9c))->f1 == 0) {
        return;
    }
    if (((Fl *)(q + 0x9c))->f0 != 0) {
        return;
    }
    if (*(u32 *)(q + 0x88) == 0) {
        return;
    }
    r9 = t & 2;
    if (r9) {
        if (UiTextPanel_GetTouchStateById(0x71) == 3) {
            k4 = 2;
        }
    }
    if (k4 == 0 && (t & 0xe) != 0) {
        if (Touch_GetPos(&b9, &b8) != 0) {
            if (HitRects_HasOtherHitAt(0, b9, b8) == 0) {
                u8 *o;
                s32 lr;
                s32 cc;
                s32 rr;
                u32 tt;
                col = _s32_div_f(b9 - *(s16 *)(q + 0x8c) - *(s16 *)(q + 0x1c), *(s16 *)(q + 0x90));
                row = _s32_div_f(b8 - *(s16 *)(q + 0x8e) - *(s16 *)(q + 0x1e), *(s16 *)(q + 0x92));
                o = *(u8 **)(q + 0x88);
                lr = o ? *(s16 *)(o + 0xa8) + *(s16 *)(o + 0xa2) + *(s16 *)(o + 0x9e) * (*(s16 *)(o + 0xa6) + *(s16 *)(o + 0xa4)) : 0;
                cc = lr % 20;
                rr = lr / 20;
                tt = t & 4;
                if (tt) {
                    *(s32 *)(p + 0x6cc) = lr;
                }
                if (lr != *(s32 *)(p + 0x6cc)) {
                    *(s32 *)(p + 0x6cc) = -1;
                }
                if (cc != col) {
                    if (tt) {
                        if (cc > col) {
                            k4 |= 0x20;
                        } else {
                            k4 |= 0x10;
                        }
                    }
                    if (cc > col) {
                        k5 |= 0x20;
                    } else {
                        k5 |= 0x10;
                    }
                }
                if (rr != row) {
                    if (tt) {
                        if (rr > row) {
                            k4 |= 0x40;
                        } else {
                            k4 |= 0x80;
                        }
                    }
                    if (rr > row) {
                        k5 |= 0x40;
                    } else {
                        k5 |= 0x80;
                    }
                }
                if (r9) {
                    if (*(s32 *)(p + 0x6cc) == lr) {
                        k4 = 1;
                        k5 = k4;
                    }
                }
            }
        }
    }
    UiList_HandleInput(*(u8 **)(q + 0x88), k4, k5, v, t);
}
