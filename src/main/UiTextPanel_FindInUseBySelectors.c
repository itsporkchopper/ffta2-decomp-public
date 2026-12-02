#include "types.h"

typedef struct UiTextPanelSelectorAccess {
    u8 pad0[0x7c];
    s32 f7c;
    u8 pad80;
    u8 slotSelector;
    u8 pad82[4];
    s8 groupSelector;
} UiTextPanelSelectorAccess;

typedef struct UiPanelGlobalAccess {
    u8 pad[0x14];
    u8 *panelContext;
} UiPanelGlobalAccess;

extern UiPanelGlobalAccess gUiWindows;
extern s32 UiTextPanel_IsInUse(UiTextPanelSelectorAccess *panel);

UiTextPanelSelectorAccess *UiTextPanel_FindInUseBySelectors(s32 groupSelector, u32 slotSelector)
{
    s32 i;
    UiTextPanelSelectorAccess *panel;

    if (gUiWindows.panelContext == 0) return 0;
    if (slotSelector >= 3) return 0;
    i = 0;
    goto cond;
body:
    panel = ((UiTextPanelSelectorAccess **)(gUiWindows.panelContext + 0x8c))[i];
    if (panel->groupSelector == groupSelector) {
        if (UiTextPanel_IsInUse(panel) != 0) {
            if (panel->slotSelector == slotSelector) return panel;
        }
    }
    i++;
cond:
    if (i < 6) goto body;
    return 0;
}
