#include "pad.h"

typedef struct {
    void *unit;
} PartyMenuUnitEntryAccess;

typedef struct {
    u8 pad0[0x6c];
    PartyMenuUnitEntryAccess *selectedEntryRecord;
    u8 pad70[0x5ec - 0x70];
    u16 viewCode;
    u16 pad5ee;
    u8 pad5f0[8];
    u32 viewArgument1;
    u32 viewArgument2;
    u16 requestedViewCode;
    u8 pad602[0x620 - 0x602];
    s32 b0 : 1;
    s32 b1 : 1;
    s32 pad2 : 9;
    s32 b11 : 1;
    s32 pad12 : 1;
    s32 b13 : 1;
} PartyMenuEquipmentContextAccess;

typedef struct {
    u8 pad[0x7c];
    PartyMenuEquipmentContextAccess *context;
    s32 messageWindowId;
    u32 choiceMode;
    u32 selectedCategoryOffset;
    u32 selectedItemId : 16;
    u32 hi : 16;
    u32 equipmentSlotIndex;
    u8 pad94[4];
    u8 windowResult;
    u8 phase;
    s8 phaseDelayCounter;
    u8 pad9b;
    s32 f0 : 1;
    s32 f1 : 1;
    s32 closeRequested : 1;
} PartyMenuEquipmentWindowAccess;

extern s32 ItemInfo_GetDetailView(void);
extern void ItemMenu_SetEquipmentListInputEnabled(s32);
extern void ItemMenu_RequestEquipmentList(void *, u8);
extern s32 ItemMenu_ReadEquipmentListResult(void *);
extern void ItemInfo_ShowItemComparison(u16);
extern s32 ItemMenu_GetEquipmentListInputEnabled(void);
extern s32 ItemMenu_IsQuantitySelectionActive(void);

extern u32 Touch_GetFlags(void);
extern s32 UiTextPanel_GetTouchStateById(s32);
extern s32 ItemInfo_GetDetailTransitionState(void);
extern s32 UiObj_SendControlEvent(void *, s32, s32);
extern s32 Unit_GetEquipmentSlotAbilityLossMask(void *, u8);
extern s32 PartyMenu_CreateMessageWindow(s32, void *, s32, s32, s32);
extern s32 PartyMenu_PollWindowInput(void *, void *, s32, u32);
extern void Sound_PlayMenuEffect(s32);
extern s32 PartyMenu_GetEquipmentValidationMessage(PartyMenuEquipmentWindowAccess *);
extern void PartyMenu_ApplyEquipmentReplacement(PartyMenuEquipmentWindowAccess *);
extern void PartyMenu_PreviewStoredEquipmentItem(PartyMenuEquipmentWindowAccess *);
extern void ItemMenu_SaveOrResetEquipmentListPosition(s32);
extern void ItemInfo_ClearStatComparison(void);
extern void ItemInfo_RequestRefresh(void);
extern s32 ItemInfo_RequestUnitTransition(void *, s32);
extern void ItemInfo_SetComparisonItem(u16);
extern s32 MenuTransition_IsIdle(void);
extern void UiObj_HideTree(void *);
extern s32 ItemMenu_PollEquipmentCostAnimation(void);
extern void ItemInfo_ShowEquipment(s32);
extern s32 ItemInfo_RequestItemTransition(u16, s32, s32);
extern s32 Stub_ReturnZero(void *, s32);

s32 PartyMenu_HandleEquipmentMessage(PartyMenuEquipmentWindowAccess *self, u32 *msg) {
    switch (msg[0]) {
    case 1:
        self->context = **(PartyMenuEquipmentContextAccess ***)(msg + 1);
        self->phase = 0;
        break;
    case 3: {
        void *unit;
        s32 detailView;
        detailView = ItemInfo_GetDetailView();
        unit = self->context->selectedEntryRecord->unit;
        self->context->requestedViewCode = 0x14;
        self->phase = 1;
        self->selectedItemId = 0;
        self->selectedCategoryOffset = 9;
        self->f0 = 0;
        self->closeRequested = 0;
        self->messageWindowId = -1;
        ItemMenu_SetEquipmentListInputEnabled(0);
        ItemMenu_RequestEquipmentList(unit, self->equipmentSlotIndex);
        self->f1 = self->context->b11;
        ItemMenu_ReadEquipmentListResult(&self->selectedCategoryOffset);
        if (detailView != 2) {
            ItemInfo_ShowItemComparison(self->selectedItemId);
        }
        break;
    }
    case 12:
        if (ItemMenu_GetEquipmentListInputEnabled() != 0) {
            if (self->phase == 1) {
                if (ItemMenu_ReadEquipmentListResult(0) == 3) {
                    if (ItemMenu_IsQuantitySelectionActive() == 0) {
                        u32 pressedInputBits = Pad_GetPressed();
                        if (Touch_GetFlags() & 2) {
                            if (UiTextPanel_GetTouchStateById(0x49) == 3) {
                                pressedInputBits = 0x100;
                            }
                        }
                        if ((pressedInputBits & 0x100) && self->selectedItemId != 0) {
                            if (ItemInfo_GetDetailTransitionState() == 2 || self->f1) {
                                UiObj_SendControlEvent(self, 0x8005, 0);
                            }
                        } else if (pressedInputBits & 0x200) {
                            if (ItemMenu_IsQuantitySelectionActive() == 0) {
                                UiObj_SendControlEvent(self, 0x8004, 0);
                            }
                        }
                    }
                }
            }
        }
        break;
    case 8:
        switch (self->phase) {
        case 1:
            switch (ItemMenu_ReadEquipmentListResult(&self->selectedCategoryOffset)) {
            case 2:
                ItemMenu_SetEquipmentListInputEnabled(1);
                break;
            case 6:
                ItemMenu_SetEquipmentListInputEnabled(0);
                self->phase = 2;
                self->closeRequested = 1;
                break;
            case 7:
                if (Unit_GetEquipmentSlotAbilityLossMask(self->context->selectedEntryRecord->unit, self->equipmentSlotIndex) != 0) {
                    self->messageWindowId = PartyMenu_CreateMessageWindow(0xcb2a, &self->choiceMode, 1, 1, 0);
                    Sound_PlayMenuEffect(0xb);
                    ItemMenu_SetEquipmentListInputEnabled(0);
                    self->phase = 4;
                } else {
                    PartyMenu_ApplyEquipmentReplacement(self);
                }
                break;
            case 8:
                self->messageWindowId = PartyMenu_CreateMessageWindow(PartyMenu_GetEquipmentValidationMessage(self), &self->choiceMode, 1, 1, 0);
                Sound_PlayMenuEffect(0xb);
                ItemMenu_SetEquipmentListInputEnabled(0);
                self->phase = 3;
                break;
            case 9:
                ItemMenu_SetEquipmentListInputEnabled(0);
                ItemMenu_SaveOrResetEquipmentListPosition(0);
                ItemInfo_ClearStatComparison();
                ItemInfo_RequestRefresh();
                if (self->f1) {
                    ItemInfo_RequestUnitTransition(self->context->selectedEntryRecord->unit, 0);
                    self->f1 = 0;
                }
                break;
            case 10:
                ItemInfo_SetComparisonItem(self->selectedItemId);
                PartyMenu_PreviewStoredEquipmentItem(self);
                break;
            }
            break;
        case 2:
            if (MenuTransition_IsIdle() != 0) {
                if (self->closeRequested) {
                    self->phase = 0;
                    UiObj_HideTree(self);
                } else {
                    if (!self->f1) {
                        ItemInfo_RequestRefresh();
                        PartyMenu_PreviewStoredEquipmentItem(self);
                    }
                    ItemMenu_SetEquipmentListInputEnabled(1);
                    self->phase = 1;
                }
            }
            break;
        case 3:
            if (PartyMenu_PollWindowInput(&self->messageWindowId, &self->windowResult, 0, self->choiceMode) != 0) {
                ItemMenu_SetEquipmentListInputEnabled(1);
                self->phase = 1;
            }
            break;
        case 4:
            if (PartyMenu_PollWindowInput(&self->messageWindowId, &self->windowResult, 0, self->choiceMode) != 0) {
                if (self->windowResult == 0) {
                    PartyMenu_ApplyEquipmentReplacement(self);
                } else {
                    ItemMenu_SetEquipmentListInputEnabled(1);
                    self->phase = 1;
                }
            }
            break;
        case 5:
            if (ItemMenu_PollEquipmentCostAnimation() != 0) {
                if (self->phaseDelayCounter > 0) {
                    self->phaseDelayCounter--;
                } else {
                    ItemMenu_SaveOrResetEquipmentListPosition(0);
                    ItemInfo_ClearStatComparison();
                    ItemInfo_RequestRefresh();
                    self->phase = 1;
                }
            }
            break;
        }
        break;
    case 13:
        switch (msg[1]) {
        case 0x8005:
            ItemInfo_ShowEquipment((s8)(u8)self->equipmentSlotIndex);
            Sound_PlayMenuEffect(8);
            self->context->viewArgument1 = self->selectedItemId;
            self->context->viewArgument2 = self->context->viewCode;
            self->context->requestedViewCode = 0xd;
            ItemMenu_SetEquipmentListInputEnabled(0);
            ItemMenu_SaveOrResetEquipmentListPosition(1);
            self->context->b13 = 1;
            break;
        case 0x8004:
            if (self->f1) {
                if (ItemInfo_RequestUnitTransition(self->context->selectedEntryRecord->unit, 0) != 0) {
                    self->f1 = 0;
                    self->f0 = 1;
                }
            } else {
                ItemMenu_ReadEquipmentListResult(&self->selectedCategoryOffset);
                if (ItemInfo_RequestItemTransition(self->selectedItemId, 0, 0) != 0) {
                    self->f1 = 1;
                    self->f0 = 1;
                }
            }
            if (self->f0) {
                Sound_PlayMenuEffect(0x10);
                self->phase = 2;
                ItemMenu_SetEquipmentListInputEnabled(0);
            }
            break;
        }
        break;
    case 6:
        self->context->b11 = self->f1;
        self->phase = 0;
        self->context->b1 = 0;
        break;
    default:
        return Stub_ReturnZero(self, 0);
    }
    return 0;
}
