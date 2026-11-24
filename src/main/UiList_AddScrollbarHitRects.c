#include "types.h"

typedef struct P {
    u8 pad[0x1c];
    s16 f1c;
    s16 f1e;
} P;

typedef struct W {
    u8 pad0[0x1c];
    s16 f1c;
    s16 f1e;
    u16 f20;
    u8 pad1[0x5e];
    P *f80;
    u8 pad2[0x12];
    s16 f96;
    u8 pad3[0x12];
    s16 faa;
    s16 fac;
    s16 fae;
    u8 pad4[0x14];
    s32 b0 : 2;
    s32 b2 : 5;
    s32 b7 : 1;
    s32 rest : 24;
} W;

typedef struct Rc {
    s32 x0, y0, x1, y1;
} Rc;

extern s32 UiList_GetVisibleRowCount(W *w);
extern void HitRects_Add(void *dst, Rc *r, s32 n);

void UiList_AddScrollbarHitRects(W *list, void *dst)
{
    Rc rect;
    s32 x, y, y2;

    if (!list->b7 || list->faa == 0) {
        return;
    }
    y2 = list->f96 * UiList_GetVisibleRowCount(list);
    x = list->f80->f1c + list->f1c - 2;
    y = list->f80->f1e + list->f1e - 2;
    if (list->b0 == 0) {
        x += list->f20 - 7;
    }
    x += list->fae;
    rect.x0 = x;
    rect.x1 = x + 0xc;
    rect.y0 = y + 0xa;
    y2 = y + y2 - 6;
    rect.y1 = y2;
    HitRects_Add(dst, &rect, 2);
    rect.y0 = y;
    rect.y1 = y + 0xa;
    HitRects_Add(dst, &rect, 2);
    rect.y0 = y2;
    rect.y1 = y2 + 0xa;
    HitRects_Add(dst, &rect, 2);
}
