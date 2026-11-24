#include "types.h"

typedef struct P {
    u8 pad[0x1c];
    s16 f1c;
    s16 f1e;
} P;

typedef struct I {
    u8 pad[0xc];
    s16 fc;
    s16 fe;
    u16 f10;
    u16 f12;
} I;

typedef struct W {
    u8 pad0[0x1c];
    s16 f1c;
    s16 f1e;
    u8 pad1[0x5c];
    u8 *f7c;
    P *f80;
    u8 pad2[0x10];
    s16 f94;
    s16 f96;
    u8 pad3[0x08];
    s16 fa0;
    u8 pad4[0x08];
    s16 faa;
    u8 pad5[0x10];
    s16 fbc;
    u8 pad7[4];
    s32 b0 : 2;
    s32 b2 : 5;
    s32 b7 : 1;
    s32 rest : 24;
} W;

typedef struct Rc {
    s32 x0, y0, x1, y1;
} Rc;

extern I *UiElement_FindById(void *p, u32 id);
extern s32 UiList_GetVisibleRowCount(W *w);
extern s32 UiList_GetVisibleColumnCount(W *w);
extern void HitRects_Add(void *dst, Rc *r, s32 n);

#pragma opt_lifetimes off
void UiList_AddGridHitRects(W *list, void *dst, u32 id, u8 flags)
{
    s32 yb;
    s32 n;
    s32 y;
    s32 col;
    s32 x;
    s32 cw;
    s32 row;
    s32 ybase;
    s32 ch;
    Rc rect;
    I *element;

    x = list->f80->f1c + list->f1c;
    ybase = list->f80->f1e + list->f1e;
    if (id != 0xffff) {
        element = UiElement_FindById(list->f7c + 0x24, id);
        x += element->fc;
        ybase += element->fe;
        list->fbc = id;
        cw = element->f10;
        ch = element->f12;
    } else {
        cw = list->f94;
        if (list->b7 && list->faa != 0) {
            cw -= 8;
        }
        ch = list->f96;
    }
    n = 0;
    row = 0;
    goto ocond;
obody:
    y = list->f96 * row + ybase;
    yb = y + ch;
    col = 0;
    goto icond;
ibody:
    if (n >= list->fa0) {
        return;
    }
    rect.x0 = list->f94 * col + x;
    rect.y0 = y;
    rect.y1 = yb;
    rect.x1 = rect.x0 + cw;
    HitRects_Add(dst, &rect, flags);
    col++;
    n++;
icond:
    if (col < UiList_GetVisibleColumnCount(list)) goto ibody;
    row++;
ocond:
    if (row < UiList_GetVisibleRowCount(list)) goto obody;
}
