#include "types.h"
typedef struct { u32 pad[5]; void *panelContext; } UiWindowsGlobalView;
extern UiWindowsGlobalView gUiWindows;
extern void *UiTextPanel_FindById(s32);
extern void UiTextPanel_SetNormalBrightness(void *, u32);
void UiTextPanel_SetNormalBrightnessById(s32 panelId, u32 normalBrightnessEnabled)
{
    void *panel;
    if (gUiWindows.panelContext == 0 || panelId == -1) return;
    panel = UiTextPanel_FindById(panelId);
    if (panel == 0) return;
    UiTextPanel_SetNormalBrightness(panel, normalBrightnessEnabled);
}
