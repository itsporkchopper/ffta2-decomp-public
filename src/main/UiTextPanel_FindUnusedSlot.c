#include "types.h"

typedef struct UiTextPanelSelectorAccess {
    u8 pad0[0x86];
    s8 groupSelector;
} UiTextPanelSelectorAccess;

typedef struct UiPanelGlobalAccess {
    u8 pad[0x14];
    u8 *panelContext;
} UiPanelGlobalAccess;

extern UiPanelGlobalAccess gUiWindows;
extern s32 UiTextPanel_IsInUse(UiTextPanelSelectorAccess *panel);

UiTextPanelSelectorAccess *UiTextPanel_FindUnusedSlot(s32 groupSelector, u32 messageId)
{
    UiTextPanelSelectorAccess *panel;
    s32 i;

    if (gUiWindows.panelContext == 0) return 0;
    i = 0;
    goto cond;
body:
    panel = ((UiTextPanelSelectorAccess **)(gUiWindows.panelContext + 0x8c))[i];
    if ((u16)(messageId + 0x22 + 0xdc00) <= 1) {
        if (i != 2) goto next;
    } else {
        if (panel->groupSelector != groupSelector) goto next;
    }
    if (UiTextPanel_IsInUse(panel) == 0) return panel;
next:
    i++;
cond:
    if (i < 6) goto body;
    return 0;
}
