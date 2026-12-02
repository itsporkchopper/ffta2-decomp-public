#include "types.h"
#include "ui_list.h"

typedef struct {
    u16 *itemIdPtr;
    u32 w4;
    u32 w8;
    u32 wc;
} BankItemView;

typedef struct {
    BankItemView items[0x90];
    u8 itemIndexByPosition[0x90];
    s16 itemCount;
    s16 h992;
    s16 h994;
    s16 h996;
} BankView;

typedef struct {
    u8 paletteIndex : 8;
    u8 pad[3];
    u32 f0 : 1;
} IconRecordView;

typedef struct {
    u8 pad[0x80];
    IconRecordView icon;
} IconSlotView;

typedef struct {
    s8 currentBankIndex;
    s8 n;
    u8 b2;
    u8 b3;
    u16 h4;
    u16 h6;
    BankView banks[8];
    IconSlotView iconSlots[8];
} BankTabsView;

typedef struct {
    u8 pad0[0x7c];
    void *listState;
    u8 pad80[0x218 - 0x80];
    BankTabsView *bankTabs;
} PartyMenuBankWindowView;


extern s32 UiList_GetVisibleRowCount(void *);
extern u32 ItemIcon_CopyTextureAndGetPaletteIndex(void *, u32);

#pragma opt_lifetimes off
#pragma opt_strength_reduction off
void PartyMenu_UpdateVisibleBankItemIcons(PartyMenuBankWindowView *self) {
    IconSlotView *iconSlot;
    s32 i;
    u32 itemId;
    BankView *bank;
    BankTabsView *bankTabs;
    u16 *itemIdPtr;
    s32 scrollAnchorIndex, itemPosition;
    UiList *listState;
    bankTabs = self->bankTabs;
    itemId = 0;
    bank = &bankTabs->banks[bankTabs->currentBankIndex];
    i = 0;
    goto cond;
body:
    listState = (UiList *)self->listState;
    if (listState != 0) {
        scrollAnchorIndex = listState->columnCount * listState->scrollRow + (listState->scrollColumn + listState->cursorColumn);
    } else {
        scrollAnchorIndex = 0;
    }
    itemPosition = i + scrollAnchorIndex;
    if (itemPosition >= bank->itemCount) {
        return;
    }
    iconSlot = &bankTabs->iconSlots[i];
    itemIdPtr = bank->items[bank->itemIndexByPosition[itemPosition]].itemIdPtr;
    if (itemIdPtr != 0) {
        itemId = *itemIdPtr;
    }
    iconSlot->icon.paletteIndex = ItemIcon_CopyTextureAndGetPaletteIndex(iconSlot, itemId);
    i++;
    iconSlot->icon.f0 = 1;
cond:
    if (i < UiList_GetVisibleRowCount(self->listState)) goto body;
}
