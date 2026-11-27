#include "types.h"

typedef struct { u16 h[8]; } E;
typedef struct { s32 x0, y0, x1, y1; } Rc;
typedef struct B {
    u8 pad[0xc];
    s16 xc;
    s16 ye;
    u16 w10;
    u16 h12;
} B;
typedef struct O {
    u8 pad0[0x1c];
    s16 x;
    s16 y;
    u8 pad1[0x90 - 0x20];
    u8 *p90;
} O;

extern E gNameEntryFirstLayoutSelectorVisualElementIds[];
extern B *UiElement_FindById(void *, u32);
extern void HitRects_Add(void *, Rc *, u32);

#pragma opt_strength_reduction off
void NameEntry_AddLayoutSelectorHitRects(O *o)
{
    Rc rc;
    u8 *q = o->p90;
    s32 i = 0;
    goto cond;
body:
    {
        B *b = UiElement_FindById((u8 *)o + 0x24, gNameEntryFirstLayoutSelectorVisualElementIds[i].h[0]);
        rc.x0 = o->x + b->xc;
        rc.y0 = o->y + b->ye;
        rc.x1 = rc.x0 + b->w10;
        rc.y1 = rc.y0 + b->h12;
        HitRects_Add(q + 0x98, &rc, 4);
        i++;
    }
cond:
    if (i < 3) goto body;
}
#pragma opt_strength_reduction reset
