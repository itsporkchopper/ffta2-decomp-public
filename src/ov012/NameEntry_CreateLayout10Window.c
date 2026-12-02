#include "name_entry.h"
#include "ui_object_message_template.h"

extern void NameEntry_HandleLayout10WindowMessage(void);
extern void *UiObj_Create(u32, u32, void *, void *);

NameEntryPanelWindow *NameEntry_CreateLayout10Window(u32 nameEntryMode, u32 layoutResourceId)
{
    UiObjectMessageTemplate s;
    s.argument0 = nameEntryMode;
    s.argument1 = layoutResourceId;
    return UiObj_Create(0, sizeof(NameEntryPanelWindow), NameEntry_HandleLayout10WindowMessage, &s);
}
