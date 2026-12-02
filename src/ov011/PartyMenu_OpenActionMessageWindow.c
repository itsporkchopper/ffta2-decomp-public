#include "save_data.h"
#include "party_menu.h"

typedef struct {
    u32 sizeMode;
    u32 verticalAnchorMode;
    u32 transitionMode;
    u32 frameStyle;
    s16 xPlacementOperand;
    s16 yPlacementOperand;
    u32 w14;
    u32 titleSelector;
    u32 revealDelayMode;
    u32 openSoundSuppressed : 1;
    u32 closeSoundSuppressed : 1;
    u32 f2 : 1;
    u32 f3 : 1;
} MessageWindowCreationParametersView;

extern void MI_CpuFill8(void *, s32, s32);
extern void MapCursor_SetSuspended(s32);
extern void MapCursor_SetMode(s32);
extern u32 Unit_GetProperty(u32, s32);
extern void Text_SetPrimaryArgument(u32);
extern u32 ItemMenu_GetEquipmentCostTotal(void);
extern u8 *SaveData_GetUnitRosterBase(void);
extern void Msg_CopyRecord(u32, void *);
extern s32 Obj_CreateMessageWindow(void *, void *);
extern void Obj_RequestOpenById(s32);

s32 PartyMenu_OpenActionMessageWindow(PartyMenuContext *self) {
    u32 textInput[4];
    MessageWindowCreationParametersView windowParameters;
    u32 messageId = 0xcb77;
    s32 historyIndex;
    MI_CpuFill8(textInput, 0, 0x10);
    MapCursor_SetSuspended(1);
    MapCursor_SetMode(4);
    self->thirdChoiceTaskState = 0x18;
    self->flagsWord &= ~PARTY_MENU_FLAG_UNK_9;
    switch (self->requestedViewCode) {
    case 10:
        Text_SetPrimaryArgument(Unit_GetProperty(*(u32 *)self->selectedEntry, 9));
        self->firstChoiceTaskState = 0xf;
        self->otherChoiceTaskState = 0xa;
        messageId += 4;
        break;
    case 11:
        Text_SetPrimaryArgument(Unit_GetProperty(*(u32 *)self->selectedEntry, 9));
        self->firstChoiceTaskState = 0x1f;
        self->otherChoiceTaskState = 0xa;
        messageId += 7;
        break;
    case 8:
    case 12:
        historyIndex = self->messageStackTop;
        messageId = self->messageStack[historyIndex];
        if (historyIndex > 0) {
            self->messageStackTop = historyIndex - 1;
            self->firstChoiceTaskState = 0x17;
            self->otherChoiceTaskState = 9;
        } else {
            self->firstChoiceTaskState = 0xf;
            self->otherChoiceTaskState = 9;
        }
        break;
    case 6:
        messageId = self->messageStack[self->messageStackTop - 1];
        self->firstChoiceTaskState = 0x25;
        self->otherChoiceTaskState = 0xf;
        self->messageStackTop = self->messageStackTop - 1;
        if (self->messageStackTop > 0) {
            self->firstChoiceTaskState = 0x17;
        }
        break;
    case 20:
        Text_SetPrimaryArgument(ItemMenu_GetEquipmentCostTotal());
        messageId = SAVE_MAIN_BLOCK_FROM_ROSTER(SaveData_GetUnitRosterBase())->gil;
        if (ItemMenu_GetEquipmentCostTotal() <= messageId) {
            self->firstChoiceTaskState = 0x2f;
            self->otherChoiceTaskState = 0x35;
            self->thirdChoiceTaskState = 0x30;
            messageId = 0xcb71;
        } else {
            self->firstChoiceTaskState = 0x35;
            self->otherChoiceTaskState = 0x30;
            messageId = 0xcb72;
            self->flagsWord |= PARTY_MENU_FLAG_UNK_9;
        }
        break;
    case 0: case 1: case 2: case 3: case 4: case 5: case 7: case 9:
    case 13: case 14: case 15: case 16: case 17: case 18: case 19:
        break;
    }
    Msg_CopyRecord(messageId, textInput);
    MI_CpuFill8(&windowParameters, 0, 0x24);
    windowParameters.revealDelayMode = 1;
    windowParameters.verticalAnchorMode = 0;
    windowParameters.xPlacementOperand = 0x7fff;
    windowParameters.sizeMode = 1;
    windowParameters.verticalAnchorMode = 0;
    windowParameters.transitionMode = 1;
    windowParameters.frameStyle = 0;
    windowParameters.yPlacementOperand = 0x10;
    windowParameters.titleSelector = 0;
    windowParameters.closeSoundSuppressed = 1;
    windowParameters.f3 = 1;
    windowParameters.openSoundSuppressed = 1;
    self->messageWindowId = Obj_CreateMessageWindow(&windowParameters, textInput);
    Obj_RequestOpenById(self->messageWindowId);
    return 0x18;
}
