#include "types.h"

typedef struct {
    u8 pad[0x8c];
    s32 f8c_0 : 1;
    s32 f8c_1 : 1;
    u8 pad2[0x1e4 - 0x90];
    void *a;
    u32 pad3[2];
    void *b;
    void *c;
} O;

extern s32 NameEntry_GetTextSlotCount(void *);
extern s32 NameEntry_HasNonBlankSlot(void *);
extern void NameEntry_SetActionAlternateVisual(void *, u32, u32);

void NameEntry_RefreshActionAvailability(O *o)
{
    if (NameEntry_GetTextSlotCount(o->c) == 0) o->f8c_0 = 0; else o->f8c_0 = 1;
    NameEntry_SetActionAlternateVisual(o->b, 0, !o->f8c_0);
    if (NameEntry_HasNonBlankSlot(o->c) != 0) o->f8c_1 = 1; else o->f8c_1 = 0;
    NameEntry_SetActionAlternateVisual(o->b, 1, !o->f8c_1);
}
