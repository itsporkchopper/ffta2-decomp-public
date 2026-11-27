#include "types.h"
typedef struct { u8 pad[0x7c]; u8 state; } O;
extern struct { u32 pad; u8 *p; } gMenuWidgetTimedEntryFlowState;
extern s32 UiWindow_IsDefaultNumericWindowPresent(O *);
extern void UiWindow_GetOrCreateNumericWindowWithDefaults(s32);
extern void UiWindow_SetDefaultNumericWindowDrawPriority(s32);
void MenuWidget_EnsureDefaultNumericWindow(O *o)
{
    s32 v = 2;
    if (UiWindow_IsDefaultNumericWindowPresent(o) != 0) return;
    if (o->state != 3 && o->state != 4 && o->state != 5) goto go;
    goto end;
go:
    if (gMenuWidgetTimedEntryFlowState.p[0] == 3) v = 4;
end:
    UiWindow_GetOrCreateNumericWindowWithDefaults(v);
    UiWindow_SetDefaultNumericWindowDrawPriority(0x5a);
}
