#include "types.h"
typedef struct { u32 pad[5]; void *f14; } G;
extern G gUiWindows;
extern void *UiTextPanel_FindById(s32);
extern void UiTextPanel_Hide(void *, u32);
void UiTextPanel_HideById(s32 a)
{
    void *p;
    if (gUiWindows.f14 == 0 || a == -1) return;
    p = UiTextPanel_FindById(a);
    if (p == 0) return;
    UiTextPanel_Hide(p, 0);
}
