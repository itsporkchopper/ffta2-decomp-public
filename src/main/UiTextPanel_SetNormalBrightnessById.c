#include "types.h"
typedef struct { u32 pad[5]; void *f14; } G;
extern G gUiWindows;
extern void *UiTextPanel_FindById(s32);
extern void UiTextPanel_SetNormalBrightness(void *, u32);
void UiTextPanel_SetNormalBrightnessById(s32 a, u32 b)
{
    void *p;
    if (gUiWindows.f14 == 0 || a == -1) return;
    p = UiTextPanel_FindById(a);
    if (p == 0) return;
    UiTextPanel_SetNormalBrightness(p, b);
}
