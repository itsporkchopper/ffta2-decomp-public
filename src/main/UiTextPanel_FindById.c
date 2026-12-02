#include "types.h"

typedef struct UiTextPanelIdView {
    u8 pad0[0x7c];
    s32 panelId;
} UiTextPanelIdView;

typedef struct UiWindowsGlobalView {
    u8 pad[0x14];
    u8 *panelContext;
} UiWindowsGlobalView;

extern UiWindowsGlobalView gUiWindows;
extern s32 UiTextPanel_IsInUse(UiTextPanelIdView *panel);

UiTextPanelIdView *UiTextPanel_FindById(s32 panelId)
{
    s32 i;
    UiTextPanelIdView *panel;

    if (gUiWindows.panelContext == 0) return 0;
    i = 0;
    goto cond;
body:
    panel = ((UiTextPanelIdView **)(gUiWindows.panelContext + 0x8c))[i];
    if (UiTextPanel_IsInUse(panel) != 0) {
        if (panel->panelId == panelId) return panel;
    }
    i++;
cond:
    if (i < 6) goto body;
    return 0;
}
