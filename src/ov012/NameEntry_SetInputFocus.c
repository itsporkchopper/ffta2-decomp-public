#include "types.h"

typedef struct {
    u8 pad[0x88];
    u8 f88;
    u8 pad2[0x1e4 - 0x89];
    void *a;
    u32 pad3;
    void *b;
    void *c;
    void *d;
} O;

extern void NameEntry_SetKeyboardFocus(void *, u32, u32);
extern void NameEntry_SetLayoutSelectorFocus(void *, s32);
extern void NameEntry_SetActionFocus(void *, s32);
extern void NameEntry_SetTextSlotFocus(void *, s32);

void NameEntry_SetInputFocus(O *o, u32 idx, s32 val)
{
    s32 x = -1;
    s32 y = -1;
    s32 z = -1;
    s32 w = -1;
    s32 v = -1;
    switch (idx) {
    case 0:
        x = (u16)val;
        y = (u16)(val >> 16);
        break;
    case 1:
        z = val;
        break;
    case 2:
        w = val;
        break;
    case 3:
        v = val;
        break;
    }
    NameEntry_SetKeyboardFocus(o->a, x, y);
    NameEntry_SetLayoutSelectorFocus(o->b, z);
    NameEntry_SetActionFocus(o->c, w);
    NameEntry_SetTextSlotFocus(o->d, v);
    o->f88 = idx;
}
