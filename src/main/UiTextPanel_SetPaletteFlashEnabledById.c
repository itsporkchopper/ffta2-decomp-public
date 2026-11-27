#include "types.h"
typedef struct { u32 pad[5]; void *f14; } G;
typedef struct { u8 pad[0x88]; u32 pad0 : 21; u32 f : 1; } P;
extern G gUiWindows;
extern P *UiTextPanel_FindById(s32);
void UiTextPanel_SetPaletteFlashEnabledById(s32 a, u32 b)
{
    P *p;
    if (gUiWindows.f14 == 0 || a == -1) return;
    p = UiTextPanel_FindById(a);
    if (p == 0) return;
    p->f = b;
}
