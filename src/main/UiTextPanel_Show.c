#include "types.h"
typedef struct { u8 pad0[0x7c]; u32 panelId; u8 pad[1]; u8 verticalSlotIndex; u16 messageId; u8 pad2[2]; s8 groupSelector; } P;
typedef struct { u32 pad[5]; void *f14; } G;
extern G gUiWindows;
extern P *UiTextPanel_FindInUseBySelectors(s32, u32);
extern P *UiTextPanel_FindById(s32);
extern P *UiTextPanel_FindUnusedSlot(s32, u32);
extern void UiTextPanel_Hide(P *, u32);
extern s32 UiTextPanel_GetStateCode(P *);
extern s32 UiTextPanel_AssignMessageAndShow(P *, s32, u32, u32);
s32 UiTextPanel_Show(s32 groupSelector, s32 panelId, u32 messageId, u32 verticalSlotIndex)
{
    P *panel;
    if (gUiWindows.f14 == 0) return 0;
    if (panelId == -1) return 0;
    panel = UiTextPanel_FindInUseBySelectors(groupSelector, verticalSlotIndex);
    if (panel != 0) {
        if (panel->panelId == panelId && panel->messageId == messageId && panel->groupSelector == groupSelector && panel->verticalSlotIndex == verticalSlotIndex) {
            if (UiTextPanel_GetStateCode(panel) < 5) return 1;
        }
        UiTextPanel_Hide(panel, 1);
    }
    panel = UiTextPanel_FindById(panelId);
    if (panel != 0) UiTextPanel_Hide(panel, 1);
    panel = UiTextPanel_FindUnusedSlot(groupSelector, messageId);
    if (panel == 0) return 0;
    return UiTextPanel_AssignMessageAndShow(panel, panelId, verticalSlotIndex, messageId);
}
