#include "types.h"
typedef struct { u32 pad[5]; void *f14; } G;
extern G gUiWindows;
extern u8 *UiTextPanel_FindById(s32);
extern void HitRects_SetEnabled(u8 *, u32);
void UiTextPanel_SetHitRectsEnabled(s32 a, u32 b)
{
    u8 *p;
    if (gUiWindows.f14 == 0 || a == -1) return;
    p = UiTextPanel_FindById(a);
    if (p == 0) return;
    HitRects_SetEnabled(p + 0x8c, b & 0xff);
}
