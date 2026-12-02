#include "ui_object.h"

extern UiObj *UiTextPanel_FindById(s32);
extern s32 UiTextPanel_PollTouchState(UiObj *);
s32 UiTextPanel_GetTouchStateById(s32 panelId)
{
    UiObj *panel = UiTextPanel_FindById(panelId);
    if (panel == 0) return 0;
    if (panel->visible == 0) return 0;
    return UiTextPanel_PollTouchState(panel);
}
