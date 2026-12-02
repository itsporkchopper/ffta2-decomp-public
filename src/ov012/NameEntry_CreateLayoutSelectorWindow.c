#include "name_entry.h"
#include "ui_object_message_template.h"

extern void NameEntry_HandleLayoutSelectorMessage(void);
extern void *UiObj_Create(u32, u32, void *, void *);

void *NameEntry_CreateLayoutSelectorWindow(u8 nameEntryMode, u8 selectedLayoutIndex, s32 initialFocusIndex, void *layoutResource, NameEntryWindow *parentWindow)
{
    struct {
        NameEntryLayoutSelectorInitArgs args;
        UiObjectMessageTemplate message;
    } layoutSelectorCreationStorage;
    layoutSelectorCreationStorage.args.nameEntryMode = nameEntryMode;
    layoutSelectorCreationStorage.args.selectedLayoutIndex = selectedLayoutIndex;
    layoutSelectorCreationStorage.args.initialFocusIndex = initialFocusIndex;
    layoutSelectorCreationStorage.args.layoutResource = layoutResource;
    layoutSelectorCreationStorage.args.parentWindow = parentWindow;
    layoutSelectorCreationStorage.message.argument0 = (u32)&layoutSelectorCreationStorage.args;
    return UiObj_Create(0, sizeof(NameEntryLayoutSelectorWindow), NameEntry_HandleLayoutSelectorMessage, &layoutSelectorCreationStorage.message);
}
