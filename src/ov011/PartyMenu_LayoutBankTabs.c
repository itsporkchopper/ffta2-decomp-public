#include "types.h"

typedef struct {
    u32 w0;
    u32 w4;
    u32 flagsAndWeights;
    s16 x;
    s16 y;
    u16 width;
    u16 height;
} PartyMenuBankTabElementAccess;

typedef struct {
    PartyMenuBankTabElementAccess *activeTabElements[8];
    PartyMenuBankTabElementAccess *inactiveTabElements[8];
    u8 pad[0x40 - 0x40];
    u8 hitRects[1];
} PartyMenuBankTabsStateAccess;

typedef struct {
    u8 pad[0x990];
    s16 rowCount;
    u8 pad2[0x998 - 0x992];
} PartyMenuBankedItemBank;

typedef struct {
    s8 bank;
    s8 bankCount;
    u8 pad[6];
    PartyMenuBankedItemBank banks[8];
} PartyMenuBankedItemStateAccess;

typedef struct { u8 pad[0x218]; PartyMenuBankedItemStateAccess *bankedItemState; } PartyMenuBankedListWindowAccess;

typedef struct {
    u8 pad[0x1c];
    s16 x;
    s16 y;
    u8 padx[4];
    u8 elementStorage[0x1d4 - 0x24];
    PartyMenuBankedListWindowAccess *bankedItemListWindow;
    u8 pad2[0x218 - 0x1d8];
    PartyMenuBankTabsStateAccess *bankTabsState;
} PartyMenuBankTabsPanelAccess;

extern void *UiElement_FindById(void *, u32);
extern s32 UiElement_GetLayoutRelativeX(void *);
extern void HitRects_Add(void *, void *, u32);
extern void UiText_SetMessage(void *, u32, u32);

#pragma opt_strength_reduction off
#pragma opt_common_subs off
#pragma opt_lifetimes off
void PartyMenu_LayoutBankTabs(PartyMenuBankTabsPanelAccess *bankTabsPanel, s32 activeBankIndex, s32 addHitRects)
{
    PartyMenuBankTabsStateAccess *bankTabsState;
    PartyMenuBankTabElementAccess **inactiveTabElements;
    PartyMenuBankedItemBank *bank;
    s32 i;
    s32 activeTabOffsetX;
    s32 inactiveTabOffsetX;
    void *labelElement;
    PartyMenuBankedItemStateAccess *bankedItemState;
    s32 hitRect[4];

    bankTabsState = bankTabsPanel->bankTabsState;
    bankedItemState = bankTabsPanel->bankedItemListWindow->bankedItemState;
    activeTabOffsetX = 0;
    inactiveTabOffsetX = 0;
    inactiveTabElements = bankTabsState->inactiveTabElements;
    labelElement = UiElement_FindById(bankTabsPanel->elementStorage, 0x1f);
    i = bankedItemState->bankCount - 1;
    goto cond1;
body1:
    bank = &bankedItemState->banks[i];
    {
        PartyMenuBankTabElementAccess *activeTabElement = bankTabsState->activeTabElements[i];
        activeTabElement->x = activeTabOffsetX + UiElement_GetLayoutRelativeX(activeTabElement);
    }
    if (bank->rowCount == 0 && i > 0) {
        activeTabOffsetX += UiElement_GetLayoutRelativeX(bankTabsState->activeTabElements[i]) - UiElement_GetLayoutRelativeX(bankTabsState->activeTabElements[i - 1]);
    }
    {
        PartyMenuBankTabElementAccess *inactiveTabElement = inactiveTabElements[i];
        inactiveTabElement->x = inactiveTabOffsetX + UiElement_GetLayoutRelativeX(inactiveTabElement);
    }
    if (bank->rowCount == 0 && i > 0) {
        inactiveTabOffsetX += UiElement_GetLayoutRelativeX(inactiveTabElements[i]) - UiElement_GetLayoutRelativeX(inactiveTabElements[i - 1]);
    }
    i--;
cond1:
    if (i >= 0) goto body1;

    i = 0;
    goto cond2;
body2:
    bank = &bankedItemState->banks[i];
    if (addHitRects != 0) {
        if (bank->rowCount != 0) {
            hitRect[0] = bankTabsPanel->x + bankTabsState->activeTabElements[i]->x;
            hitRect[1] = bankTabsPanel->y + bankTabsState->activeTabElements[i]->y;
            hitRect[2] = hitRect[0] + bankTabsState->activeTabElements[i]->width;
            hitRect[3] = hitRect[1] + bankTabsState->activeTabElements[i]->height;
        } else {
            hitRect[0] = -16;
            hitRect[1] = -16;
            hitRect[2] = -16;
            hitRect[3] = -16;
        }
        HitRects_Add(bankTabsState->hitRects, hitRect, 4);
    }
    if (activeBankIndex == i) {
        *(volatile u32 *)&bankTabsState->activeTabElements[i]->flagsAndWeights |= 0x400000;
        inactiveTabElements[i]->flagsAndWeights &= ~0x400000;
        UiText_SetMessage(labelElement, (u16)(i + 0x4656), 0);
    } else if (bank->rowCount != 0) {
        bankTabsState->activeTabElements[i]->flagsAndWeights &= ~0x400000;
        inactiveTabElements[i]->flagsAndWeights |= 0x400000;
    } else {
        bankTabsState->activeTabElements[i]->flagsAndWeights &= ~0x400000;
        inactiveTabElements[i]->flagsAndWeights &= ~0x400000;
    }
    i++;
cond2:
    if (i < bankedItemState->bankCount) goto body2;
}
