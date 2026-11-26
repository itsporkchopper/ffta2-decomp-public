#include "types.h"

extern void UiObj_Create(u32 a, u32 b, void *c, void *d);
extern s32 MenuWidget_HandleOscillatingCellOverlayMessage(u8 *a, u32 *b);

void MenuWidget_CreateOscillatingCellOverlay(u32 a)
{
    struct { u32 a; u32 b; u32 *c; u32 d; } s;
    s.a = a;
    s.c = &s.a;
    UiObj_Create(0, 0xc0, MenuWidget_HandleOscillatingCellOverlayMessage, &s.b);
}
