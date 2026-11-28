#include "types.h"

typedef struct {
    u32 messageId;
    s32 w4;
    u32 w8;
} PartyMenuAbilityGroupMessageView;

typedef struct {
    u32 labelTextAddress;
    u16 learningProgressSum;
    u16 learningLimitSum;
    u32 abilityGroupId : 16;
    u32 rest : 16;
} PartyMenuAbilityGroupRowView;

typedef struct {
    u8 pad0[0x9e];
    s16 columnCount;
    u8 pad9f[0xa2 - 0xa0];
    s16 cursorColumn;
    s16 cursorRow;
    s16 scrollRow;
    s16 scrollColumn;
    u8 padaa[0xc4 - 0xaa];
    u32 pad0c4 : 5;
    u32 inputEnabled : 1;
} PartyMenuAbilityGroupListPrefixView;

typedef struct {
    u8 pad0[0x5f4];
    u32 viewArgument0;
    u32 viewArgument1;
    u16 h5fc;
    u16 h5fe;
    u16 nextViewCode;
} PartyMenuAbilityGroupContextPrefixView;

typedef struct PartyMenuAbilityGroupWindowView PartyMenuAbilityGroupWindowView;
struct PartyMenuAbilityGroupWindowView {
    u8 pad0[0x7c];
    PartyMenuAbilityGroupListPrefixView *listChild;
    u8 pad80[4];
    PartyMenuAbilityGroupContextPrefixView *context;
    u8 x88[0x1dc - 0x88];
    s32 (*cleanupCallback)(PartyMenuAbilityGroupWindowView *);
    u8 pad1e0[4];
    s32 (*confirmationCallback)(PartyMenuAbilityGroupWindowView *, PartyMenuAbilityGroupMessageView *);
    u8 pad1e8[0x1fc - 0x1e8];
    s8 helpWaitState;
    u8 pad1fd[0x218 - 0x1fd];
    PartyMenuAbilityGroupRowView *groupRows;
    u32 w21c;
};

extern void PartyMenu_InitConfiguredWindow(PartyMenuAbilityGroupWindowView *, PartyMenuAbilityGroupMessageView *);
extern void PartyMenu_RefreshConfiguredListWindow(PartyMenuAbilityGroupWindowView *, PartyMenuAbilityGroupMessageView *);
extern void PartyMenu_CleanupConfiguredWindow(PartyMenuAbilityGroupWindowView *, PartyMenuAbilityGroupMessageView *);
extern void PartyMenu_DispatchWindowCallback(PartyMenuAbilityGroupWindowView *, PartyMenuAbilityGroupMessageView *);
extern void PartyMenu_BeginLinkedWindowHide(PartyMenuAbilityGroupWindowView *);
extern s32 PartyMenu_FreeWindowStorage(PartyMenuAbilityGroupWindowView *);
extern s32 Stub_ReturnZero(PartyMenuAbilityGroupWindowView *, s32);
extern void HitRects_Register(void *);
extern void HitRects_Unregister(void *);
extern void UiTextPanel_HideById(s32);
extern u32 Pad_GetPressed(void);
extern u32 Pad_GetRepeat(void);
extern u32 Pad_GetHeld(void);
extern u32 Touch_GetFlags(void);
extern s32 UiTextPanel_GetTouchStateById(s32);
extern s32 UiList_HandleInput(PartyMenuAbilityGroupListPrefixView *, u32, u32, u32, u32);
extern void Sound_PlayMenuEffect(s32);
extern void UiList_SendIndexedControlEvent(PartyMenuAbilityGroupListPrefixView *, s32);
extern s32 ItemInfo_GetDetailTransitionState(void);
extern s32 ItemInfo_IsDetailTransitioning(void);
extern s32 HelpWindow_IsReady(void);
extern s32 HelpWindow_IsClosed(void);
extern void UiObj_SetHitTestEnabled(PartyMenuAbilityGroupListPrefixView *, s32);
extern s32 ItemInfo_GetDetailView(void);
extern void UiTextPanel_SetPaletteFlashEnabledById(s32, s32);
extern void ItemInfo_ShowAbilityCategory(u32);
extern void ItemInfo_ShowEquipment(s32);

#pragma opt_propagation off
s32 PartyMenu_HandleAbilityGroupListMessage(PartyMenuAbilityGroupWindowView *self, PartyMenuAbilityGroupMessageView *msg) {
    switch (msg->messageId) {
    case 1:
        PartyMenu_InitConfiguredWindow(self, msg);
        break;
    case 3:
        PartyMenu_RefreshConfiguredListWindow(self, msg);
        break;
    case 5:
        if (self->listChild != 0) {
            HitRects_Register(self->x88);
        }
        break;
    case 4:
        if (self->listChild != 0) {
            HitRects_Unregister(self->x88);
        }
        UiTextPanel_HideById(0x24);
        UiTextPanel_HideById(0x41);
        break;
    case 6:
        PartyMenu_CleanupConfiguredWindow(self, msg);
        break;
    case 12: {
        u32 pressedKeys = Pad_GetPressed();
        u32 repeatKeys = Pad_GetRepeat();
        u32 heldKeys = Pad_GetHeld();
        u32 touchFlags = Touch_GetFlags();
        if (touchFlags & 2) {
            if (UiTextPanel_GetTouchStateById(0x41) == 3) {
                pressedKeys = 2;
            } else if (UiTextPanel_GetTouchStateById(0x24) == 3) {
                pressedKeys = 0x100;
            } else if (UiTextPanel_GetTouchStateById(0x20) == 3) {
                pressedKeys = 0x800;
            }
        }
        if (UiList_HandleInput(self->listChild, pressedKeys, repeatKeys, heldKeys, touchFlags) == 0) {
            if (pressedKeys & 0x800) {
                Sound_PlayMenuEffect(8);
                UiList_SendIndexedControlEvent(self->listChild, 0x8003);
            } else if (pressedKeys & 0x100) {
                PartyMenuAbilityGroupListPrefixView *listChild = self->listChild;
                s32 selectedRowIndex;
                if (listChild == 0) {
                    selectedRowIndex = 0;
                } else {
                    selectedRowIndex = listChild->columnCount * (listChild->scrollRow + listChild->cursorRow) + (listChild->scrollColumn + listChild->cursorColumn);
                }
                if (self->groupRows[selectedRowIndex].abilityGroupId != 0) {
                    if (ItemInfo_GetDetailTransitionState() == 2) {
                        UiList_SendIndexedControlEvent(self->listChild, 0x8004);
                    }
                }
            }
        }
        break;
    }
    case 8: {
        s32 listInputEnabled;
        PartyMenuAbilityGroupListPrefixView *listChild;
        listInputEnabled = ItemInfo_IsDetailTransitioning() == 1 ? 0 : (listInputEnabled = 0, 1);
        listChild = self->listChild;
        if (listChild != 0) {
            listChild->inputEnabled = listInputEnabled;
        }
        if (self->helpWaitState != 0) {
            if (HelpWindow_IsReady() != 0 || HelpWindow_IsClosed() != 0) {
                self->helpWaitState = 0;
            }
            if (self->helpWaitState == 0) {
                UiObj_SetHitTestEnabled(self->listChild, 1);
            }
        }
        break;
    }
    case 13:
        switch (msg->w4 - 0x8000) {
        case 0:
        case 3:
            PartyMenu_DispatchWindowCallback(self, msg);
            break;
        case 1:
            if (self->confirmationCallback == 0) {
                return 1;
            }
            return self->confirmationCallback(self, msg);
        case 2:
            PartyMenu_BeginLinkedWindowHide(self);
            break;
        case 4: {
            s32 detailView = ItemInfo_GetDetailView();
            UiTextPanel_SetPaletteFlashEnabledById(0x24, 1);
            if (detailView == 1) {
                ItemInfo_ShowAbilityCategory(self->groupRows[msg->w8].abilityGroupId);
                Sound_PlayMenuEffect(8);
            } else if (detailView == 4) {
                ItemInfo_ShowEquipment(-1);
                Sound_PlayMenuEffect(8);
                self->context->viewArgument0 = self->groupRows[msg->w8].abilityGroupId;
                self->context->viewArgument1 = 0x65;
                self->context->nextViewCode = 0xf;
                self->w21c &= ~0x400;
                PartyMenu_BeginLinkedWindowHide(self);
            }
            break;
        }
        }
        break;
    case 2:
        if (self->cleanupCallback != 0) {
            self->cleanupCallback(self);
        }
        PartyMenu_FreeWindowStorage(self);
        break;
    default:
        return Stub_ReturnZero(self, 0);
    }
    return 0;
}
