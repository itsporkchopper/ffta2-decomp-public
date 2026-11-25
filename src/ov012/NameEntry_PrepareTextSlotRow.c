#include "types.h"

typedef struct W {
    u8 pad0[8];
    u32 pad8 : 22;
    u32 f22 : 1;
    u32 padb : 9;
    u8 pad1[0x1c - 0xc];
    u32 w1c;
    u32 w20;
} W;

typedef struct O {
    u8 pad0[0x85];
    u8 b85;
    u8 b86;
    u8 b87;
    s32 w88;
    s32 f0 : 1;
    s32 f1 : 1;
    s32 fpad : 30;
    u16 h90[1];
} O;

extern W *UiElement_FindById(void *, u32);
extern void UiText_SetString(W *, void *, u32);

s32 NameEntry_PrepareTextSlotRow(O *o, void *sub, s32 unused, s32 i)
{
    u32 t;
    void *p;
    W *c;
    t = 0;
    if (!o->f0 && i == o->b87) t = 1;
    UiElement_FindById(sub, 1)->f22 = t;
    if (o->w88 != o->b87) t = 0;
    UiElement_FindById(sub, 2)->f22 = t;
    c = UiElement_FindById(sub, 0);
    if (i < o->b85) {
        p = &o->h90[i];
    } else {
        p = 0;
    }
    if (o->f1) {
        UiText_SetString(c, p, 0);
        if (i == o->b86 - 1) o->f1 = 0;
    } else {
        c->w20 = (u32)p;
        c->w1c = 0;
    }
    return 1;
}
