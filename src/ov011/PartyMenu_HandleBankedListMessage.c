#include "types.h"

typedef struct {
    u16 *a;
    u32 b;
    u32 c;
    s32 f0 : 1;
    s32 f1 : 1;
} PartyMenuBankedRowAccess;

typedef struct {
    PartyMenuBankedRowAccess s[0x90];
    u8 order[0x90];
    s16 h990;
    s16 cur;
    s16 h994;
    s16 h996;
} Bank;

typedef struct {
    u32 lo : 8;
    u32 mid : 8;
    s32 f16 : 1;
} PartyMenuBankedSelectionBits;

typedef struct {
    s8 activeBankIndex;
    s8 n;
    s8 b2;
    u8 b3;
    u8 pad4[2];
    s16 h6;
    Bank banks[8];
    u8 pad[0x440];
    PartyMenuBankedSelectionBits fl;
} PartyMenuBankedListStateAccess;

typedef struct {
    u8 pad[0x7c];
    u8 *f7c;
    u8 pad2[0xc4 - 0x80];
    u32 w_c4_0 : 5;
    u32 f5 : 1;
} PartyMenuBankedListChildAccess;

typedef struct {
    u8 pad[0x5ec];
    u16 viewCode;
    u8 pad2[0x5f8 - 0x5ee];
    u32 viewArgument1;
    u32 viewArgument2;
    u16 requestedViewCode;
    u8 pad3[1];
    u8 savedTaskState;
    u8 pad4[0x620 - 0x604];
    u32 w620_0 : 11;
    s32 f11 : 1;
} PartyMenuBankedContextAccess;

typedef struct PartyMenuBankedWindowAccess PartyMenuBankedWindowAccess;
struct PartyMenuBankedWindowAccess {
    u8 pad[0x7c];
    PartyMenuBankedListChildAccess *listChild;
    u8 pad2[4];
    PartyMenuBankedContextAccess *context;
    u8 f88[0x1d0 - 0x88];
    void *f1d0;
    u8 pad3[0x1dc - 0x1d4];
    void (*destroyMessageCallback)(PartyMenuBankedWindowAccess *);
    void (*f1e0)(PartyMenuBankedWindowAccess *, void *);
    s32 (*f1e4)(PartyMenuBankedWindowAccess *, void *);
    u8 pad4[8];
    s32 (*windowResultCallback)(PartyMenuBankedWindowAccess *, u32);
    u8 messageWindowIdBytes[4];
    u32 choiceMode;
    s8 b1fc;
    u8 pad5[3];
    u16 repeatInputBits;
    u16 pressedInputBits;
    u8 pad6[0x211 - 0x204];
    u8 windowResult;
    u16 messageId;
    u8 pad7[0x218 - 0x214];
    PartyMenuBankedListStateAccess *listState;
    u32 lo : 8;
    s32 f8 : 1;
    s32 f9 : 1;
    s32 f10 : 1;
    s32 f11 : 1;
    s32 f12 : 1;
    s32 f13 : 1;
    s32 f14 : 1;
    s32 f15 : 1;
    s32 f16 : 1;
    s32 f17 : 1;
};

typedef struct { s32 type; s32 sub; s32 idx; } Msg;

extern void PartyMenu_InitConfiguredWindow(PartyMenuBankedWindowAccess *, void *);
extern void PartyMenu_RefreshConfiguredListWindow(PartyMenuBankedWindowAccess *, void *);
extern void HitRects_Register(void *);
extern void HitRects_Unregister(void *);
extern void *PartyMenu_GetSelectedEntry(PartyMenuBankedWindowAccess *);
extern void ItemInfo_RequestMenuRestoreAfterUnitTypeEquipmentPermissionView(void);
extern void ItemInfo_RequestUnitTransition(void *, u32);
extern void ItemInfo_RequestItemToUnitViewTransition(void *);
extern void UiWindow_RequestDefaultNumericWindowClose(void);
extern void ItemInfo_RequestMenuRestoreAfterItemView(void);
extern void ItemInfo_ClearStatComparison(void);
extern void UiTextPanel_SetGroupOffset(u32, u32, u32);
extern void UiTextPanel_HideById(u32);
extern void PartyMenu_CleanupConfiguredWindow(PartyMenuBankedWindowAccess *, void *);
extern s32 Pad_GetPressed(void);
extern s32 Pad_GetRepeat(void);
extern s32 Pad_GetHeld(void);
extern u32 Touch_GetFlags(void);
extern s32 UiTextPanel_GetTouchStateById(u32);
extern s32 PartyMenu_FindBankedListTouchHit(void *, u32);
extern s32 UiList_HandleInput(void *, s32, s32, s32, u32);
extern void UiList_SendIndexedControlEvent(void *, u32);
extern s32 ItemInfo_IsDetailTransitioning(void);
extern void UiObj_SetHitTestEnabled(void *, s32);
extern s32 PartyMenu_PollWindowInput(void *, void *, u32, void *);
extern s32 PartyMenu_CreateMessageWindow(s32, void *, s32, s32, s32);
extern s32 MenuTransition_IsIdle(void);
extern void ItemInfo_RequestRefresh(void);
extern void PartyMenu_PreviewEquipmentSelection(PartyMenuBankedWindowAccess *, s32);
extern s32 HelpWindow_IsClosed(void);
extern void UiTextPanel_SetHitRectsEnabled(u32, u32);
extern void UiTextPanel_SetPaletteFlashEnabledById(u32, u32);
extern void Sound_PlayMenuEffect(u32);
extern void Sound_PlayMenuHenseiEffect(u32);
extern void PartyMenu_BuildBankedItemRows(PartyMenuBankedWindowAccess *);
extern void PartyMenu_UpdateVisibleBankItemIcons(PartyMenuBankedWindowAccess *);
extern void UiList_SetScrollAndSelection(void *, u32, u32, u32);
extern void UiElements_ClearTextUploadMarks(void *);
extern void PartyMenu_BeginLinkedWindowHide(PartyMenuBankedWindowAccess *);
extern s32 PartyMenu_IsLastNonemptyBankSelected(PartyMenuBankedWindowAccess *);
extern s32 PartyMenu_AdvanceBankSelection(PartyMenuBankedWindowAccess *);
extern s32 PartyMenu_IsBankSelectionAtStart(PartyMenuBankedWindowAccess *);
extern s32 PartyMenu_SelectPreviousNonemptyBank(PartyMenuBankedWindowAccess *);
extern s32 PartyMenu_SelectBank(PartyMenuBankedWindowAccess *, s32);
extern void PartyMenu_RefreshCurrentBankView(PartyMenuBankedWindowAccess *);
extern void ItemInfo_ShowEquipment(s32);
extern s32 func_02111664(void *);
extern s32 ItemInfo_RequestItemTransition(u32, u32, u32);
extern void PartyMenu_FreeWindowStorage(PartyMenuBankedWindowAccess *);
extern s32 Stub_ReturnZero(PartyMenuBankedWindowAccess *, u32);

#pragma opt_propagation off
s32 PartyMenu_HandleBankedListMessage(PartyMenuBankedWindowAccess *window, Msg *msg)
{
    PartyMenuBankedListStateAccess *listState = window->listState;
    s32 z = 0;

    switch (msg->type) {
    case 1:
        PartyMenu_InitConfiguredWindow(window, msg);
        break;
    case 3:
        PartyMenu_RefreshConfiguredListWindow(window, msg);
        window->f12 = window->context->f11;
        break;
    case 5:
        if (window->listChild != 0) {
            HitRects_Register(window->f88);
        }
        if (window->f16) {
            window->f15 = 1;
            window->messageId = 0xcba4;
            window->lo = 4;
            *(u32 *)window->messageWindowIdBytes = PartyMenu_CreateMessageWindow(window->messageId, 0, 1, (u8)window->lo, 0);
            UiObj_SetHitTestEnabled(window->listChild, 0);
            UiTextPanel_SetHitRectsEnabled(0x49, 0);
            UiTextPanel_SetHitRectsEnabled(0x24, 0);
        }
        break;
    case 4:
        if (window->listChild != 0) {
            HitRects_Unregister(window->f88);
        }
        if (window->f12 && !window->f17) {
            if (listState->b3 == 2) {
                ItemInfo_RequestMenuRestoreAfterUnitTypeEquipmentPermissionView();
            } else {
                ItemInfo_RequestUnitTransition(PartyMenu_GetSelectedEntry(window), 0);
            }
            window->f12 = 0;
        }
        if (listState->b3 == 1) {
            if (!window->f12 && !window->f17) {
                ItemInfo_RequestItemToUnitViewTransition(PartyMenu_GetSelectedEntry(window));
            }
        } else if (listState->b3 == 2) {
            UiWindow_RequestDefaultNumericWindowClose();
            if (!window->f12 && !window->f17) {
                if (window->context->requestedViewCode != 0xd) {
                    ItemInfo_RequestMenuRestoreAfterItemView();
                }
            }
        } else {
            if (!window->f12 && !window->f17) {
                ItemInfo_ClearStatComparison();
            }
        }
        window->context->f11 = window->f12;
        UiTextPanel_SetGroupOffset(2, 0, 0);
        UiTextPanel_HideById(0x24);
        if (!window->f17) {
            UiTextPanel_HideById(0x49);
        }
        break;
    case 6:
        PartyMenu_CleanupConfiguredWindow(window, msg);
        break;
    case 12: {
        s32 pressedInputBits = Pad_GetPressed();
        s32 repeatInputBits = Pad_GetRepeat();
        s32 heldInputBits = Pad_GetHeld();
        u32 touchFlags = Touch_GetFlags();
        s32 touchHitIndex = -1;
        if (touchFlags & 2) {
            if (UiTextPanel_GetTouchStateById(0x24) == 3) {
                pressedInputBits = 2;
            } else if (UiTextPanel_GetTouchStateById(0x49) == 3) {
                pressedInputBits = 0x100;
            }
        } else if (touchFlags & 5) {
            touchHitIndex = PartyMenu_FindBankedListTouchHit(window->f1d0, touchFlags);
            if (touchHitIndex != -1 && listState->h6 != touchHitIndex) {
                repeatInputBits = 0x10;
                if (touchFlags & 4) {
                    pressedInputBits = repeatInputBits;
                }
            }
        }
        if (UiList_HandleInput(window->listChild, pressedInputBits, repeatInputBits, heldInputBits, touchFlags) != 0) {
            break;
        }
        if ((listState->n > 1 && (repeatInputBits & 0x30)) || (pressedInputBits & 0x30)) {
            window->repeatInputBits = repeatInputBits;
            window->pressedInputBits = pressedInputBits;
            if (!listState->fl.f16) {
                listState->h6 = touchHitIndex;
            }
            UiList_SendIndexedControlEvent(window->listChild, 0x8004);
        } else if (pressedInputBits & 0x100) {
            UiList_SendIndexedControlEvent(window->listChild, 0x8007);
        } else if (pressedInputBits & 0x200) {
            UiList_SendIndexedControlEvent(window->listChild, 0x8006);
        } else if (pressedInputBits & 0x800) {
            if (listState->b3 == 1 && !listState->fl.f16) {
                UiList_SendIndexedControlEvent(window->listChild, 0x8003);
            }
        }
        break;
    }
    case 8: {
        s32 r = (ItemInfo_IsDetailTransitioning() == 1) ? z : 1;
        if (window->listChild != 0) {
            window->listChild->f5 = r;
        }
        if (window->f14) {
            UiObj_SetHitTestEnabled(window->listChild, 0);
            if (PartyMenu_PollWindowInput(window->messageWindowIdBytes, &window->windowResult, 0, window->choiceMode) != 0) {
                s32 callbackResult = 0;
                if (window->windowResultCallback != 0) {
                    callbackResult = window->windowResultCallback(window, window->windowResult);
                }
                window->f14 = 0;
                if (callbackResult == 0 && !window->f15 && !window->f16) {
                    UiObj_SetHitTestEnabled(window->listChild, 1);
                }
            }
            break;
        }
        if (window->f13) {
            if (MenuTransition_IsIdle() == 0) {
                break;
            }
            if (!window->f12 && listState->b3 == 0) {
                PartyMenuBankedListStateAccess *currentListState = window->listState;
                Bank *bank = &currentListState->banks[currentListState->activeBankIndex];
                u8 *listBytes = (u8 *)window->listChild;
                s32 selectedRowIndex;
                u16 *itemIdPointer;
                if (listBytes == 0) {
                    selectedRowIndex = 0;
                } else {
                    selectedRowIndex = *(s16 *)(listBytes + 0x9e) * (*(s16 *)(listBytes + 0xa6) + *(s16 *)(listBytes + 0xa4))
                        + (*(s16 *)(listBytes + 0xa8) + *(s16 *)(listBytes + 0xa2));
                }
                itemIdPointer = bank->s[bank->order[selectedRowIndex]].a;
                if (itemIdPointer != 0) {
                    z = *itemIdPointer;
                }
                ItemInfo_RequestRefresh();
                PartyMenu_PreviewEquipmentSelection(window, z);
            }
            window->f13 = 0;
        }
        if (window->b1fc != 0) {
            if (HelpWindow_IsClosed() != 0) {
                window->b1fc = 0;
            }
            if (window->b1fc == 0 && !window->f15 && !window->f16) {
                UiObj_SetHitTestEnabled(window->listChild, 1);
            }
        } else if (window->f15) {
            if (PartyMenu_PollWindowInput(window->messageWindowIdBytes, 0, (u8)window->lo, 0) != 0) {
                window->f15 = 0;
                window->f16 = 0;
                window->b1fc = 6;
                UiTextPanel_SetHitRectsEnabled(0x49, 1);
                UiTextPanel_SetHitRectsEnabled(0x24, 1);
            }
        }
        break;
    }
    case 13:
        switch (msg->sub - 0x8000) {
        case 0:
            if (window->f1e0 != 0) {
                window->f1e0(window, msg);
            }
            break;
        case 1:
            if (window->f1e4 != 0) {
                s32 callbackResult = window->f1e4(window, msg);
                if (callbackResult == 2) {
                    window->f14 = 1;
                    *(u32 *)window->messageWindowIdBytes = PartyMenu_CreateMessageWindow(window->messageId, &window->choiceMode, 1, 0, 0);
                    UiObj_SetHitTestEnabled(window->listChild, z);
                }
                return callbackResult;
            }
            return 1;
        case 2: {
            Bank *bank = &listState->banks[listState->activeBankIndex];
            PartyMenuBankedRowAccess *selectedRow = &bank->s[bank->order[msg->idx]];
            UiTextPanel_SetPaletteFlashEnabledById(0x24, 1);
            if (listState->fl.f16) {
                selectedRow->f1 = 0;
                listState->fl.f16 = 0;
                PartyMenu_BuildBankedItemRows(window);
                UiList_SetScrollAndSelection(window->listChild, listState->fl.lo, listState->fl.mid, 0);
                PartyMenu_UpdateVisibleBankItemIcons(window);
                if (window->listChild != 0 && window->listChild->f7c != 0) {
                    UiElements_ClearTextUploadMarks(window->listChild->f7c + 0x24);
                }
            } else {
                window->f17 = 0;
                PartyMenu_BeginLinkedWindowHide(window);
            }
            break;
        }
        case 3:
            Sound_PlayMenuEffect(0xb);
            window->messageId = 0xcb92;
            window->f14 = 1;
            *(u32 *)window->messageWindowIdBytes = PartyMenu_CreateMessageWindow(window->messageId, &window->choiceMode, 1, 0, 0);
            UiObj_SetHitTestEnabled(window->listChild, z);
            break;
        case 4:
            if (listState->fl.f16) {
                if (window->pressedInputBits != 0) {
                    Sound_PlayMenuEffect(0xa);
                }
            } else {
                if (listState->h6 == z - 1) {
                    if (window->repeatInputBits & 0x10) {
                        if (PartyMenu_IsLastNonemptyBankSelected(window) == 0) {
                            z = PartyMenu_AdvanceBankSelection(window);
                        } else if (window->pressedInputBits & 0x10) {
                            z = PartyMenu_AdvanceBankSelection(window);
                        }
                    } else if (window->repeatInputBits & 0x20) {
                        if (PartyMenu_IsBankSelectionAtStart(window) == 0) {
                            z = PartyMenu_SelectPreviousNonemptyBank(window);
                        } else if (window->pressedInputBits & 0x20) {
                            z = PartyMenu_SelectPreviousNonemptyBank(window);
                        }
                    }
                } else {
                    z = PartyMenu_SelectBank(window, listState->h6);
                }
                if (z != 0) {
                    Sound_PlayMenuEffect(8);
                    PartyMenu_RefreshCurrentBankView(window);
                }
            }
            break;
        case 5:
            break;
        case 7: {
            Bank *bank;
            UiTextPanel_SetPaletteFlashEnabledById(0x49, 1);
            if (listState->b3 == 0) {
                ItemInfo_ShowEquipment(listState->b2);
            }
            window->f17 = 1;
            bank = &window->listState->banks[window->listState->activeBankIndex];
            Sound_PlayMenuEffect(8);
            window->context->savedTaskState = 0xf;
            window->context->viewArgument1 = *bank->s[bank->order[msg->idx]].a;
            window->context->viewArgument2 = window->context->viewCode;
            window->context->requestedViewCode = 0xd;
            window->f10 = 0;
            PartyMenu_BeginLinkedWindowHide(window);
            break;
        }
        case 6: {
            UiTextPanel_SetPaletteFlashEnabledById(0x49, z);
            if (window->f12) {
                if (func_02111664(PartyMenu_GetSelectedEntry(window)) != 0) {
                    window->f12 = 0;
                    window->f13 = 1;
                }
            } else {
                PartyMenuBankedListStateAccess *currentListState = window->listState;
                Bank *bank = &currentListState->banks[currentListState->activeBankIndex];
                u16 *rowValuePointer = bank->s[bank->order[msg->idx]].a;
                if (rowValuePointer != 0) {
                    z = *rowValuePointer;
                }
                if (ItemInfo_RequestItemTransition(z, 0, 0) != 0) {
                    window->f12 = 1;
                    window->f13 = 1;
                }
            }
            if (window->f13) {
                Sound_PlayMenuEffect(0x10);
                window->b1fc = 6;
                UiObj_SetHitTestEnabled(window->listChild, 0);
            }
            break;
        }
        }
        break;
    case 2:
        if (window->destroyMessageCallback != 0) {
            window->destroyMessageCallback(window);
        }
        PartyMenu_FreeWindowStorage(window);
        break;
    default:
        return Stub_ReturnZero(window, 0);
    }
    return 0;
}
