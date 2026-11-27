#include "types.h"

typedef struct {
    u8 pad0[0x8];
    s32 st;
} Self;

typedef struct {
    u8 pad0[0x5ec];
    u16 h5ec;
    u16 h5ee;
    u8 pad5f0[0x600 - 0x5f0];
    u16 h600;
    u8 pad602[0x620 - 0x602];
    s32 f0 : 1;
    s32 f1 : 1;
} G;

extern G *gPartyMenu;

extern void PartyMenu_CreateContext(void *);
extern void PartyMenu_BeginItemViewWithLowestCategoryItem(void);
extern void ItemIcon_StartPaletteLoad(s32);
extern void ItemIcon_StartBankLoad(s32, s32);
extern s32 ItemIcon_PollLoads(void);
extern s32 ItemInfo_IsMenuTransitionIdle(void);
extern void PartyMenu_BeginUiResourceLoads(G *);
extern s32 UiResource_AreLoadsComplete(void);
extern void PartyMenu_CreateChildWindows(G *);
extern void PartyMenu_UnloadStoredMessageGroups(G *);
extern void PartyMenu_LoadViewMessageGroups(G *);
extern s32 PartyMenu_AreStoredMessageGroupsLoaded(G *);
extern s32 MsgGroup_PollAllPendingLoads(void);
extern s32 PartyMenu_ProcessViewRequest(G *);
extern void MsgGroup_Unload(s32);
extern void PartyMenu_TeardownWindowSlots(G *);
extern s32 PartyMenu_PollWindowSlotsAbsent(G *);
extern void PartyMenu_ReleaseTexturesAndLoadedData(G *);
extern void ItemIcon_UnloadSlot(s32);
extern void PartyMenu_FreeContext(void);

void PartyMenu_StepItemMenuOverlay(Self *self) {
    G *g = gPartyMenu;
    switch (self->st) {
    case 3:
        PartyMenu_CreateContext(self);
        PartyMenu_BeginItemViewWithLowestCategoryItem();
        ItemIcon_StartPaletteLoad(5);
        ItemIcon_StartBankLoad(0, 5);
        ItemIcon_StartBankLoad(1, 5);
        ItemIcon_StartBankLoad(2, 5);
        self->st = 4;
        break;
    case 4:
        if (ItemIcon_PollLoads() != 0) {
            if (ItemInfo_IsMenuTransitionIdle() != 0) {
                self->st = 5;
            }
        }
        break;
    case 5:
        PartyMenu_BeginUiResourceLoads(g);
        self->st = 6;
        break;
    case 6:
        if (UiResource_AreLoadsComplete() != 0) {
            PartyMenu_CreateChildWindows(g);
            g->h5ee = 0x16;
            self->st = 9;
        }
        break;
    case 9:
        g->f1 = 1;
        g->h5ec = g->h5ee;
        g->h600 = 1;
        PartyMenu_UnloadStoredMessageGroups(g);
        PartyMenu_LoadViewMessageGroups(g);
        self->st = 10;
        break;
    case 10:
        if (PartyMenu_AreStoredMessageGroupsLoaded(g) != 0) {
            if (MsgGroup_PollAllPendingLoads() != 0) {
                self->st = PartyMenu_ProcessViewRequest(g);
            }
        }
        break;
    case 16:
        if (!g->f1) {
            MsgGroup_Unload(0x34);
            PartyMenu_UnloadStoredMessageGroups(g);
            if (g->h600 != 1) {
                g->h5ee = g->h600;
                self->st = 9;
            } else {
                PartyMenu_TeardownWindowSlots(g);
                self->st = 0x39;
            }
        }
        break;
    case 0x39:
        if (PartyMenu_PollWindowSlotsAbsent(g) != 0) {
            if (ItemInfo_IsMenuTransitionIdle() != 0) {
                PartyMenu_ReleaseTexturesAndLoadedData(g);
                ItemIcon_UnloadSlot(3);
                ItemIcon_UnloadSlot(0);
                ItemIcon_UnloadSlot(1);
                ItemIcon_UnloadSlot(2);
                PartyMenu_FreeContext();
                self->st = 2;
            }
        }
        break;
    }
}
