#include "types.h"

typedef struct {
    u16 a;
    u32 b;
} S;

typedef struct {
    S s;
    u32 x;
    S *p;
    u32 y;
} W;

extern s32 ItemSelect_HandleHelpPanelEvent();
extern s32 UiObj_Create(s32 a, s32 b, void *fn, void *c);

s32 ItemSelect_CreateHelpPanel(u16 a, u32 b)
{
    W w;

    w.s.a = a;
    w.s.b = b;
    w.p = &w.s;
    return UiObj_Create(0, 0x88, ItemSelect_HandleHelpPanelEvent, &w.x);
}
