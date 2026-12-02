#pragma opt_lifetimes off
#include "party_menu.h"

extern void MI_CpuFill8(void *, s32, s32);
extern u32 Msg_GetString(u16, s32, s32);
extern u32 UiTextPanel_GetMinimumGroupY(u32 horizontalGroupIndex);
extern s32 Obj_CreateListWindow(ObjListWindowCreateInfo *config, u8 *listData);
extern void Obj_RequestOpenById(s32 objectId);
extern void Obj_SetCurrentById(s32 objectId);

s32 PartyMenu_CreateSelectionWindow(u8 *self) {
    PartyMenuUnitSortWindow *window = (PartyMenuUnitSortWindow *)self;
    ObjListWindowCreateInfo selectionInput;
    ObjListWindowRowData *choiceRows = &window->sortChoiceRows;
    s32 choiceCount = 0;
    s32 id;
    s32 windowId;
    MI_CpuFill8(&selectionInput, 0, 0x4c);
    selectionInput.primaryTitleSelector = 0;
    selectionInput.secondaryTitleSelector = 0;
    MI_CpuFill8(choiceRows, 0, 0x510);
    selectionInput.widthMode = 1;
    selectionInput.transitionMode = 1;
    selectionInput.placementCornerMode = 3;
    selectionInput.initialChoice = 0;
    selectionInput.primaryTitleSelector = 4;
    selectionInput.flagsWord |= 4;
    selectionInput.minimumWidthPixels = 0x48;
    id = 0x23a7;
    goto c1;
l1:
    choiceRows->primaryTexts[choiceCount] = Msg_GetString(id, 0, 0);
    choiceRows->rowItemIds[choiceCount] = id - 0x23a6;
    choiceCount++;
    id++;
c1:
    if (id <= 0x23b4) goto l1;
    selectionInput.xOffsetPixels = 0;
    selectionInput.yOffsetPixels = (s32)UiTextPanel_GetMinimumGroupY(0) - 0xc4;
    choiceRows->rowCount = choiceCount;
    selectionInput.visibleRowCount = (choiceCount > 8) ? 8 : choiceCount;
    selectionInput.initialChoice = id = 0;
    goto c2;
l2:
    if (window->selectedSortChoice == choiceRows->rowItemIds[id]) {
        selectionInput.initialChoice = id;
        goto done;
    }
    id++;
c2:
    if (id < choiceCount) goto l2;
done:
    windowId = Obj_CreateListWindow(&selectionInput, (u8 *)choiceRows);
    window->selectionWindowId = windowId;
    Obj_RequestOpenById(windowId);
    Obj_SetCurrentById(window->selectionWindowId);
    return 1;
}
