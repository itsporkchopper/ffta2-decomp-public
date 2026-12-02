#include "types.h"

typedef struct {
    u32 *activeTabElements[8];
    u32 *inactiveTabElements[8];
} PartyMenuBankTabsState;

typedef struct {
    s8 activeBankIndex;
    s8 bankCount;
} PartyMenuBankedItemStateView;

typedef struct { u8 pad[0x218]; PartyMenuBankedItemStateView *bankedItemState; } Obj2;

typedef struct {
    u8 pad[0x24];
    u8 elementStorage[0x1d4 - 0x24];
    Obj2 *bankedItemListWindow;
    u8 pad2[0x218 - 0x1d8];
    PartyMenuBankTabsState *tabState;
} Obj;

extern void PartyMenu_EnsureAndClearWindowStorage(void *, u32);
extern void HitRects_Init(void *);
extern u32 *UiElement_FindById(void *, u32);
extern void PartyMenu_LayoutBankTabs(void *, s32, u32);
extern s32 PartyMenu_CountNonemptyBanks(void *);

s32 PartyMenu_InitializeBankTabsPanel(Obj *window)
{
    u32 **inactiveTabElements;
    PartyMenuBankTabsState *tabState;
    PartyMenuBankedItemStateView *bankedItemState;
    s32 i;

    PartyMenu_EnsureAndClearWindowStorage(window, 0x184);
    tabState = window->tabState;
    HitRects_Init((u8 *)tabState + 0x40);
    inactiveTabElements = tabState->inactiveTabElements;
    tabState->activeTabElements[0] = UiElement_FindById(window->elementStorage, 8);
    tabState->inactiveTabElements[0] = UiElement_FindById(window->elementStorage, 9);
    tabState->activeTabElements[1] = UiElement_FindById(window->elementStorage, 0xb);
    inactiveTabElements[1] = UiElement_FindById(window->elementStorage, 0xc);
    tabState->activeTabElements[2] = UiElement_FindById(window->elementStorage, 0xe);
    inactiveTabElements[2] = UiElement_FindById(window->elementStorage, 0xf);
    tabState->activeTabElements[3] = UiElement_FindById(window->elementStorage, 0x11);
    inactiveTabElements[3] = UiElement_FindById(window->elementStorage, 0x12);
    tabState->activeTabElements[4] = UiElement_FindById(window->elementStorage, 0x14);
    inactiveTabElements[4] = UiElement_FindById(window->elementStorage, 0x15);
    tabState->activeTabElements[5] = UiElement_FindById(window->elementStorage, 0x17);
    inactiveTabElements[5] = UiElement_FindById(window->elementStorage, 0x18);
    tabState->activeTabElements[6] = UiElement_FindById(window->elementStorage, 0x1a);
    inactiveTabElements[6] = UiElement_FindById(window->elementStorage, 0x1b);
    tabState->activeTabElements[7] = UiElement_FindById(window->elementStorage, 0x1d);
    inactiveTabElements[7] = UiElement_FindById(window->elementStorage, 0x1e);
    bankedItemState = window->bankedItemListWindow->bankedItemState;
    i = 0;
    goto cond;
body:
    tabState->activeTabElements[i][2] &= ~0x400000;
    inactiveTabElements[i][2] &= ~0x400000;
    i++;
cond:
    if (i < bankedItemState->bankCount) goto body;
    PartyMenu_LayoutBankTabs(window, bankedItemState->activeBankIndex, 1);
    if (PartyMenu_CountNonemptyBanks(window->bankedItemListWindow) <= 1) {
        u32 *w = UiElement_FindById(window->elementStorage, 4);
        w[2] &= ~0x400000;
        w = UiElement_FindById(window->elementStorage, 5);
        w[2] &= ~0x400000;
    } else {
        u32 *w = UiElement_FindById(window->elementStorage, 4);
        w[2] |= 0x400000;
        w = UiElement_FindById(window->elementStorage, 5);
        w[2] |= 0x400000;
    }
    return 0;
}
