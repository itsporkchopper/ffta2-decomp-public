#include "types.h"

typedef struct UiTextPanelInactiveAccess {
    u8 pad0[0x88];
    s32 pad : 17;
    s32 inactive : 1;
} UiTextPanelInactiveAccess;

s32 UiTextPanel_IsInUse(UiTextPanelInactiveAccess *panel)
{
    if (panel == 0) return 0;
    return panel->inactive == 0;
}
