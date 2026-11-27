#pragma opt_propagation off
#include "types.h"
typedef struct {
    u8 pad[0x96];
    s16 f96;
    u8 pad2[0x9c - 0x98];
    s16 f9c;
    s16 f9e;
    u8 pad3[2];
    s16 fa2;
    s16 fa4;
    s16 fa6;
    s16 fa8;
} W;
typedef struct {
    u8 pad[0x87];
    u8 f87;
    u8 pad88[0x90 - 0x88];
    u32 p90;
    u8 pad2[0x1d6 - 0x94];
    u8 f1d6;
    u8 pad3[0x3e4 - 0x1d7];
    W *p3e4;
} S;
typedef struct { s32 v; u8 pad[0x10]; } E14;
#define WW ((W *)w8)
extern s32 UiList_GetVisibleRowCount(W *w);
extern u16 Pad_GetHeld(void);
extern u16 Pad_GetRepeat(void);
extern u32 Touch_GetFlags(void);
extern u32 Touch_GetPos(u8 *a, u8 *b);
extern s32 HitRects_FindFilteredIndexAt(void *a, u32 b, u32 c, u32 d);
extern s32 HitRects_FindAt(void *a, u32 b, u32 c, u32 d);
extern void UiList_SetScrollAndSelection(void *a, u32 b, u32 c, u32 d);
extern void Sound_PlayMenuEffect(u32 a);

void MenuWidget_HandleListScrollInput(S *a) {
    s32 mid;
    s32 step;
    s32 spc;
    s32 r4;
    s32 r11;
    s32 r5;
    enum { SEARCH_W40_MIN = (-2147483647 - 1), SEARCH_W40_MAX = 2147483647 } e;
    u16 r6;
    u16 r7;
    s32 sp8;
    s32 s16v;
    u16 v;
    u8 x11, x10;
    s32 H;
    s32 half;
    s32 r9;
    W *w;
    u32 changed = 0;
    u32 flags;
    if (a == 0) {
        return;
    }
    if (a->f87 != 0) {
        return;
    }
    w = a->p3e4;
    if (w == 0) {
        return;
    }
    r4 = UiList_GetVisibleRowCount(w);
    step = r4;
    if (a->f1d6 <= r4) {
        return;
    }
    if (w == 0) {
        r9 = 0;
    } else {
        r9 = w->f9e * w->fa6 + (w->fa8 + w->fa2);
    }
    r6 = Pad_GetHeld();
    r7 = Pad_GetRepeat();
    flags = Touch_GetFlags();
    if (flags & 0xc) {
        if (Touch_GetPos(&x11, &x10) != 0) {
            r5 = HitRects_FindFilteredIndexAt((u8 *)a + 0x8c, x11, x10, 2);
            spc = HitRects_FindAt((u8 *)a + 0x8c, x11, x10, 2);
            if (r5 == 0) {
                H = w->f9c;
                r11 = w->f96 * r4 - 0x18;
                sp8 = (r4 * r11) / H;
                if (r9 >= H - r4) {
                    v = r11 - sp8;
                } else {
                    v = (r9 * r11) / H;
                }
                mid = v + sp8 / 2;
                { s32 off = spc * 0x14; u8 *ba = (u8 *)&a->p90; e = *(s32 *)(ba + off); }
                if (x10 - e > mid + sp8 / 2) {
                    r6 = 0x400;
                    r5 = 2;
                } else if (x10 - e < mid - sp8 / 2) {
                    r6 = 0x400;
                    r5 = 1;
                }
            }
            if (flags & 8) {
                if (r5 == 1) {
                    r7 |= 0x40;
                } else if (r5 == 2) {
                    r7 |= 0x80;
                }
            }
        }
    }
    if (r7 & 0x40) {
        if (r9 > 0) {
            if (r6 & 0x400) {
                r9 -= r4;
            } else {
                r9 -= 1;
            }
            if (r9 < 0) {
                r9 = 0;
            }
            changed = 1;
        }
    } else if (r7 & 0x80) {
        if (r9 + r4 < a->f1d6) {
            if (r6 & 0x400) {
                r9 += step;
            } else {
                r9 += 1;
            }
            if (r9 > a->f1d6 - r4) {
                r9 = a->f1d6 - r4;
            }
            changed = 1;
        }
    }
    if (changed) {
        UiList_SetScrollAndSelection(a->p3e4, r9, r9, 0);
        Sound_PlayMenuEffect(8);
    }
}
