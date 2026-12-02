#pragma opt_propagation off
#include "menu_widget_grid.h"

typedef struct MenuWidgetEntryGridChoiceMessageIdTable { u16 messageIds[2][6]; } MenuWidgetEntryGridChoiceMessageIdTable;

typedef struct MenuWidgetGridEntryMessageRequestStorage {
    u32 sizeMode;
    u32 verticalAnchorMode;
    u32 transitionMode;
    u32 frameStyle;
    s16 xPlacementOperand;
    s16 yPlacementOperand;
    u32 w14;
    u32 titleSelector;
    u32 revealDelayMode;
    s32 b0 : 1;
    s32 b1 : 1;
    s32 b2 : 1;
    s32 textAdvanceInputSuppressed : 1;
    s32 pad20 : 28;
    u16 messageId;
    u16 pad26;
    u8 *host;
    u16 advanceButtonMask;
    u32 w30;
} MenuWidgetGridEntryMessageRequestStorage;

const MenuWidgetEntryGridChoiceMessageIdTable gMenuWidgetEntryGridChoiceMessageIdStorage = {{
    { 0x0000, 0xb069, 0xb06a, 0xb06b, 0xb068, 0xb06c },
    { 0x0000, 0xb064, 0xb065, 0xb066, 0xb063, 0xb067 },
}};
extern void MI_CpuFill8(void *destination, u32 fillValue, u32 byteCount);
extern BOOL MenuWidget_HasNonzeroEntryResultCode(u32 entryId);
extern BOOL MenuWidget_HasAlternateEntryGridMessage(u32 entryId);
extern u32 MenuWidget_GetEntryDisplayVariant(u32 entryId);
extern u8 *UiWindow_CreateMessageRequest(MenuWidgetGridEntryMessageRequestStorage *requestParameters);
extern void UiWindow_OpenRequest(u8 *object);

void MenuWidget_CreateGridEntryMessageRequest(MenuWidgetEntryGrid *grid)
{
    MenuWidgetGridEntryMessageRequestStorage requestStorage;
    MenuWidgetEntryGridChoiceMessageIdTable choiceMessageIds;
    u32 entryId;
    u32 displayVariant;
    u32 useAlternateMessage;

    choiceMessageIds = gMenuWidgetEntryGridChoiceMessageIdStorage;
    if (grid->entryMessageRequest != 0) {
        return;
    }
    entryId = grid->cells[grid->selectedCellIndex].entryId;
    if (entryId == 0xffff) {
        return;
    }
    if (MenuWidget_HasNonzeroEntryResultCode(entryId) == 0) {
        return;
    }
    displayVariant = MenuWidget_GetEntryDisplayVariant(entryId);
    if (displayVariant == 0) {
        return;
    }
    useAlternateMessage = 0;
    if (MenuWidget_HasAlternateEntryGridMessage(entryId) != 0) {
        useAlternateMessage = 1;
    }
    MI_CpuFill8(&requestStorage, 0, 0x34);
    requestStorage.host = (u8 *)grid;
    requestStorage.messageId = choiceMessageIds.messageIds[useAlternateMessage][displayVariant];
    requestStorage.advanceButtonMask = 0x803;
    MI_CpuFill8(&requestStorage, 0, 0x24);
    {
        u32 active = 1;
        u32 inactive = 0;
        requestStorage.frameStyle = inactive;
        requestStorage.revealDelayMode = active;
        requestStorage.textAdvanceInputSuppressed = 1;
        requestStorage.yPlacementOperand = 0x8b;
        requestStorage.yPlacementOperand -= 0x10;
        requestStorage.yPlacementOperand -= 0x28;
        requestStorage.xPlacementOperand = 0x7fff;
        requestStorage.verticalAnchorMode = inactive;
        requestStorage.transitionMode = active;
        requestStorage.sizeMode = active;
        requestStorage.yPlacementOperand /= 2;
        requestStorage.titleSelector = inactive;
    }
    {
        u8 *object = UiWindow_CreateMessageRequest(&requestStorage);
        grid->entryMessageRequest = object;
        UiWindow_OpenRequest(object);
    }
}
