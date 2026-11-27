#include "types.h"
typedef struct { u32 pad[5]; u32 *f14; } G;
extern G gUiWindows;
extern s32 UiTextPanel_IsInUse(u32);
s32 UiTextPanel_AreAllRegisteredSlotsUnused(void)
{
    s32 i;
    if (gUiWindows.f14 == 0) return 0;
    i = 0;
    goto cond;
body:
    if (UiTextPanel_IsInUse(gUiWindows.f14[0x23 + i]) != 0) return 0;
    i++;
cond:
    if (i < 6) goto body;
    return 1;
}
