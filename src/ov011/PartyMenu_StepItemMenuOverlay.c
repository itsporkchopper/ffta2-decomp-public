#include "party_menu.h"

typedef struct {
    u8 pad0[0x8];
    s32 state;
} PartyMenuOverlayTaskView;

extern PartyMenuContext *PartyMenu_CreateContext(u32 *);
extern void PartyMenu_BeginItemViewWithLowestCategoryItem(void);
extern void ItemIcon_StartPaletteLoad(s32);
extern void ItemIcon_StartBankLoad(s32, s32);
extern s32 ItemIcon_PollLoads(void);
extern s32 ItemInfo_IsMenuTransitionIdle(void);
extern void PartyMenu_BeginUiResourceLoads(PartyMenuContext *);
extern s32 UiResource_AreLoadsComplete(void);
extern void PartyMenu_CreateChildWindows(PartyMenuContext *);
extern void PartyMenu_UnloadStoredMessageGroups(PartyMenuContext *);
extern void PartyMenu_LoadViewMessageGroups(PartyMenuContext *);
extern s32 PartyMenu_AreStoredMessageGroupsLoaded(PartyMenuContext *);
extern s32 MsgGroup_PollAllPendingLoads(void);
extern s32 PartyMenu_ProcessViewRequest(PartyMenuContext *);
extern void MsgGroup_Unload(s32);
extern void PartyMenu_TeardownWindowSlots(PartyMenuContext *);
extern s32 PartyMenu_PollWindowSlotsAbsent(PartyMenuContext *);
extern void PartyMenu_ReleaseTexturesAndLoadedData(PartyMenuContext *);
extern void ItemIcon_UnloadSlot(s32);
extern void PartyMenu_FreeContext(void);

void PartyMenu_StepItemMenuOverlay(PartyMenuOverlayTaskView *self) {
    PartyMenuContext *partyMenu = gPartyMenu;
    switch (self->state) {
    case 3:
        PartyMenu_CreateContext((u32 *)self);
        PartyMenu_BeginItemViewWithLowestCategoryItem();
        ItemIcon_StartPaletteLoad(5);
        ItemIcon_StartBankLoad(0, 5);
        ItemIcon_StartBankLoad(1, 5);
        ItemIcon_StartBankLoad(2, 5);
        self->state = 4;
        break;
    case 4:
        if (ItemIcon_PollLoads() != 0) {
            if (ItemInfo_IsMenuTransitionIdle() != 0) {
                self->state = 5;
            }
        }
        break;
    case 5:
        PartyMenu_BeginUiResourceLoads(partyMenu);
        self->state = 6;
        break;
    case 6:
        if (UiResource_AreLoadsComplete() != 0) {
            PartyMenu_CreateChildWindows(partyMenu);
            partyMenu->requestedViewCode = 0x16;
            self->state = 9;
        }
        break;
    case 9:
        partyMenu->flags.viewRequestPending = 1;
        partyMenu->viewCode = partyMenu->requestedViewCode;
        partyMenu->returnViewCode = 1;
        PartyMenu_UnloadStoredMessageGroups(partyMenu);
        PartyMenu_LoadViewMessageGroups(partyMenu);
        self->state = 10;
        break;
    case 10:
        if (PartyMenu_AreStoredMessageGroupsLoaded(partyMenu) != 0) {
            if (MsgGroup_PollAllPendingLoads() != 0) {
                self->state = PartyMenu_ProcessViewRequest(partyMenu);
            }
        }
        break;
    case 16:
        if (!partyMenu->flags.viewRequestPending) {
            MsgGroup_Unload(0x34);
            PartyMenu_UnloadStoredMessageGroups(partyMenu);
            if (partyMenu->returnViewCode != 1) {
                partyMenu->requestedViewCode = partyMenu->returnViewCode;
                self->state = 9;
            } else {
                PartyMenu_TeardownWindowSlots(partyMenu);
                self->state = 0x39;
            }
        }
        break;
    case 0x39:
        if (PartyMenu_PollWindowSlotsAbsent(partyMenu) != 0) {
            if (ItemInfo_IsMenuTransitionIdle() != 0) {
                PartyMenu_ReleaseTexturesAndLoadedData(partyMenu);
                ItemIcon_UnloadSlot(3);
                ItemIcon_UnloadSlot(0);
                ItemIcon_UnloadSlot(1);
                ItemIcon_UnloadSlot(2);
                PartyMenu_FreeContext();
                self->state = 2;
            }
        }
        break;
    }
}
