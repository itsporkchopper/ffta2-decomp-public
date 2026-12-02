#include "types.h"
typedef struct { u8 pad[0x88]; s32 referenceCount; } UiTextPanelGroupView;
typedef struct { u32 pad[5]; UiTextPanelGroupView *panelGroup; } UiWindowsGlobalView;
extern UiWindowsGlobalView gUiWindows;
extern void UiTextPanel_HandleGroupMessage(void);
extern void UiObj_Create(u32, u32, void (*)(void), u32);
void UiTextPanel_AcquireGroup(void)
{
    UiTextPanelGroupView *panelGroup = gUiWindows.panelGroup;
    if (panelGroup != 0) {
        panelGroup->referenceCount++;
        return;
    }
    UiObj_Create(0, 0xa4, UiTextPanel_HandleGroupMessage, 0);
}
