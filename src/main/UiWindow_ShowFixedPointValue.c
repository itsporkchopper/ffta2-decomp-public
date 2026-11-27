#include "types.h"
typedef struct { u32 pad[6]; void *f18; } G;
extern G gUiWindows;
extern void UiWindow_SetFixedPointValue(void *);
extern void UiObj_ShowTree(void *);
void UiWindow_ShowFixedPointValue(void *a)
{
    if (gUiWindows.f18 == 0) return;
    UiWindow_SetFixedPointValue(a);
    UiObj_ShowTree(gUiWindows.f18);
}
