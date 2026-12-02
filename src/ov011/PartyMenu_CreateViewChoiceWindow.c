#pragma opt_lifetimes off
#include "party_menu.h"

extern void MI_CpuFill8(void *, s32, s32);
extern u32 Msg_GetString(u16, s32, s32);
extern u32 UiTextPanel_GetMinimumGroupY(u32 horizontalGroupIndex);
extern s32 PartyMenu_GetEntryMode(void);
extern s32 Obj_CreateListWindow(void *, void *);
extern void PartyMenu_UpdateTextPanel(PartyMenuContext *);

s32 PartyMenu_CreateViewChoiceWindow(PartyMenuContext *self) {
    ObjListWindowCreateInfo selectionInput;
    ObjListWindowRowData *choiceRows = &self->viewChoiceRows;
    s32 choiceCount = 0;
    s32 id;
    MI_CpuFill8(&selectionInput, 0, 0x4c);
    selectionInput.primaryTitleSelector = 0;
    selectionInput.secondaryTitleSelector = 0;
    MI_CpuFill8(choiceRows, 0, 0x510);
    selectionInput.widthMode = 1;
    selectionInput.transitionMode = 1;
    selectionInput.placementCornerMode = 3;
    selectionInput.initialChoice = 0;
    selectionInput.primaryTitleSelector = 3;
    selectionInput.minimumWidthPixels = 0x48;
    selectionInput.flagsWord |= 0xc;
    switch (PartyMenu_GetEntryMode()) {
    case 0:
    case 4:
        choiceRows->primaryTexts[0] = Msg_GetString(0x237e, 0, 0);
        choiceRows->rowItemIds[0] = 3;
        choiceRows->primaryTexts[1] = Msg_GetString(0x237f, 0, 0);
        choiceRows->rowItemIds[1] = 5;
        choiceRows->primaryTexts[2] = Msg_GetString(0x2380, 0, 0);
        choiceRows->rowItemIds[2] = 6;
        choiceRows->primaryTexts[3] = Msg_GetString(0x2381, 0, 0);
        choiceRows->rowItemIds[3] = 7;
        choiceCount = 4;
        if (PartyMenu_GetEntryMode() == 0) {
            choiceRows->primaryTexts[4] = Msg_GetString(0x2382, 0, 0);
            choiceRows->rowItemIds[4] = 8;
            choiceCount = 5;
        }
        PartyMenu_UpdateTextPanel(self);
        break;
    case 1:
        choiceRows->primaryTexts[0] = Msg_GetString(0x23b5, 0, 0);
        choiceRows->rowItemIds[0] = 10;
        choiceRows->primaryTexts[1] = Msg_GetString(0x237c, 0, 0);
        choiceRows->rowItemIds[1] = 2;
        choiceRows->primaryTexts[2] = Msg_GetString(0x237d, 0, 0);
        choiceRows->rowItemIds[2] = 4;
        choiceRows->primaryTexts[3] = Msg_GetString(0x23b6, 0, 0);
        choiceRows->rowItemIds[3] = 11;
        choiceCount = 4;
        break;
    case 2:
        choiceRows->primaryTexts[0] = Msg_GetString(0x2382, 0, 0);
        choiceRows->rowItemIds[0] = 12;
        choiceRows->primaryTexts[1] = Msg_GetString(0x237c, 0, 0);
        choiceRows->rowItemIds[1] = 2;
        choiceRows->primaryTexts[2] = Msg_GetString(0x237d, 0, 0);
        choiceRows->rowItemIds[2] = 4;
        choiceRows->primaryTexts[3] = Msg_GetString(0x23b6, 0, 0);
        choiceRows->rowItemIds[3] = 11;
        choiceCount = 4;
        break;
    case 3:
        choiceRows->primaryTexts[0] = Msg_GetString(0x237c, 0, 0);
        choiceRows->rowItemIds[0] = 2;
        choiceRows->primaryTexts[1] = Msg_GetString(0x237d, 0, 0);
        choiceRows->rowItemIds[1] = 4;
        choiceRows->primaryTexts[2] = Msg_GetString(0x2383, 0, 0);
        choiceRows->rowItemIds[2] = 9;
        choiceCount = 3;
        break;
    }
    selectionInput.xOffsetPixels = 0;
    selectionInput.yOffsetPixels = UiTextPanel_GetMinimumGroupY(0) - 0xc4;
    id = 0;
    goto c2;
l2:
    if (self->requestedViewCode == choiceRows->rowItemIds[id]) {
        selectionInput.initialChoice = id;
        goto done;
    }
    id++;
c2:
    if (id < choiceCount) goto l2;
done:
    choiceRows->rowCount = choiceCount;
    selectionInput.visibleRowCount = choiceRows->rowCount;
    return Obj_CreateListWindow(&selectionInput, choiceRows);
}
