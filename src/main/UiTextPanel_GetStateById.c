#include "types.h"
typedef struct { u32 pad[5]; void *panelContext; } UiWindowsGlobalView;
extern UiWindowsGlobalView gUiWindows;
extern void *UiTextPanel_FindById(s32);
extern s32 UiTextPanel_GetStateCode(void *);
s32 UiTextPanel_GetStateById(s32 panelId)
{
    void *panel;
    if (gUiWindows.panelContext == 0) return 0;
    panel = UiTextPanel_FindById(panelId);
    if (panel == 0) return 0;
    return UiTextPanel_GetStateCode(panel);
}
