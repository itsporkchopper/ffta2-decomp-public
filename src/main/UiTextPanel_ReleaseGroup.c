#include "types.h"
typedef struct { u8 pad[0x88]; s32 referenceCount; } UiTextPanelGroupView;
typedef struct { u32 pad[5]; UiTextPanelGroupView *panelGroup; } UiWindowsGlobalView;
extern UiWindowsGlobalView gUiWindows;
extern void UiObj_Destroy(UiTextPanelGroupView *);
void UiTextPanel_ReleaseGroup(void)
{
    UiTextPanelGroupView *panelGroup = gUiWindows.panelGroup;
    if (panelGroup == 0) return;
    if (panelGroup->referenceCount > 0) {
        panelGroup->referenceCount--;
        return;
    }
    UiObj_Destroy(panelGroup);
}
