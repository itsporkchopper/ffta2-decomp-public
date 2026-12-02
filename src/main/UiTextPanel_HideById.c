#include "types.h"
typedef struct { u32 pad[5]; void *panelContext; } UiWindowsGlobalView;
extern UiWindowsGlobalView gUiWindows;
extern void *UiTextPanel_FindById(s32);
extern void UiTextPanel_Hide(void *, u32);
void UiTextPanel_HideById(s32 panelId)
{
    void *panel;
    if (gUiWindows.panelContext == 0 || panelId == -1) return;
    panel = UiTextPanel_FindById(panelId);
    if (panel == 0) return;
    UiTextPanel_Hide(panel, 0);
}
