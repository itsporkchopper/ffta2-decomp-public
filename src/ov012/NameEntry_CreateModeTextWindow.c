#include "name_entry.h"
#include "ui_object_message_template.h"

extern void NameEntry_HandleModeTextWindowMessage(void);
extern NameEntryPanelWindow *UiObj_Create(s32, s32, void *, void *);

NameEntryPanelWindow *NameEntry_CreateModeTextWindow(u32 nameEntryMode, u32 layoutResourceId) {
    UiObjectMessageTemplate s;
    s.argument0 = nameEntryMode;
    s.argument1 = layoutResourceId;
    return UiObj_Create(0, sizeof(NameEntryPanelWindow), NameEntry_HandleModeTextWindowMessage, &s);
}
