#include "types.h"

typedef struct Ent { u32 pad[2]; u32 pad2 : 22; u32 f : 1; } Ent;
typedef struct Fl { s32 pad : 2; s32 f2 : 1; } Fl;
typedef struct Q { u8 pad[2]; u8 m; u8 kind : 4; u8 b4 : 1; u8 b5 : 1; u8 b6 : 1; u8 b7 : 1; } Q;

extern u32 gMenuWidgetMaskedIconListElementIds[];
extern Ent *UiElement_FindById(u8 *p, u32 n);
extern void MenuWidget_GetIconGridCellRectangle(u8 *p, u32 v, s16 *o);
extern void UiImage_SetTextureRectIndex(Ent *e, u32 a);
extern void UiImage_SetPaletteIndex(Ent *e, u32 a);

#pragma opt_lifetimes off
BOOL MenuWidget_DrawMaskedIconListItem(u8 *p, u8 *base, u32 unused, u32 idx)
{
    s16 r[4];
    Q *q;
    s32 i;
    u32 on;
    u32 in = 1;
    u32 a;
    volatile u32 b;
    Ent *e;

    MenuWidget_GetIconGridCellRectangle(p, idx, r);
    if (r[0] > *(s16 *)(p + 0x98)) {
        in = 0;
    } else if (r[2] < *(s16 *)(p + 0x94)) {
        in = 0;
    } else if (r[1] > *(s16 *)(p + 0x9a)) {
        in = 0;
    } else if (r[3] < *(s16 *)(p + 0x96)) {
        in = 0;
    }
    if (in == 0) {
        return 0;
    }
    q = (Q *)(*(u8 **)(p + 0x84) + idx * 4);
    i = 0;
    goto cond;
body:
    e = UiElement_FindById(base, gMenuWidgetMaskedIconListElementIds[i]);
    on = (q->m & (1 << i)) ? 1 : 0;
    if (((Fl *)(p + 0x9c))->f2 == 0) {
        on = 0;
    }
    e->f = on;
    i++;
cond:
    if (i < 8) goto body;
    on = 1;
    switch (q->kind) {
    case 11:
        on = 0;
        break;
    case 8:
        a = q->b6 ? 0x1b : 0x16;
        b = 4;
        break;
    case 4:
        a = q->b6 ? 0x1c : 0x17;
        b = 5;
        break;
    case 5:
        a = q->b6 ? 0x1d : 0x18;
        b = 6;
        break;
    case 3:
        a = q->b6 ? 0x1a : 0x15;
        b = 3;
        break;
    case 9:
        a = q->b6 ? 0x1e : 0x19;
        b = 7;
        break;
    default:
        on = 0;
        break;
    }
    if (((Fl *)(p + 0x9c))->f2 == 0) {
        on = 0;
    }
    e = UiElement_FindById(base, 0xb);
    e->f = on;
    if (on) {
        UiImage_SetTextureRectIndex(e, a);
        UiImage_SetPaletteIndex(e, b);
    }
    on = q->b5 ? 1 : 0;
    if (((Fl *)(p + 0x9c))->f2 == 0) {
        on = 0;
    }
    e = UiElement_FindById(base, 0xa);
    e->f = on;
    if (on) {
        UiImage_SetTextureRectIndex(e, (u8)(q->b6 ? 0x20 : 0x1f));
    }
    return 1;
}
