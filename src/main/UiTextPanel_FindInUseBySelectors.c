#include "types.h"

typedef struct UiTextPanelSelectorAccess {
    u8 pad0[0x7c];
    s32 f7c;
    u8 pad80;
    u8 f81;
    u8 pad82[4];
    s8 f86;
} UiTextPanelSelectorAccess;

typedef struct UiPanelGlobalAccess {
    u8 pad[0x14];
    u8 *panelContext;
} UiPanelGlobalAccess;

extern UiPanelGlobalAccess gUiWindows;
extern s32 UiTextPanel_IsInUse(UiTextPanelSelectorAccess *o);

UiTextPanelSelectorAccess *UiTextPanel_FindInUseBySelectors(s32 a, u32 b)
{
    s32 i;
    UiTextPanelSelectorAccess *panel;

    if (gUiWindows.panelContext == 0) return 0;
    if (b >= 3) return 0;
    i = 0;
    goto cond;
body:
    panel = ((UiTextPanelSelectorAccess **)(gUiWindows.panelContext + 0x8c))[i];
    if (panel->f86 == a) {
        if (UiTextPanel_IsInUse(panel) != 0) {
            if (panel->f81 == b) return panel;
        }
    }
    i++;
cond:
    if (i < 6) goto body;
    return 0;
}
