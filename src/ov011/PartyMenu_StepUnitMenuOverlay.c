#include "types.h"

typedef struct {
    u32 w0;
    u8 pad4[0x6e - 4];
    u8 b6e;
    u8 b6f;
} P;

typedef struct G {
    u8 pad0[0x6c];
    P *p6c;
    P *p70;
    u8 pad74[0xc8 - 0x74];
    s32 wc8;
    s32 wcc;
    u8 padd0[0x5ec - 0xd0];
    u16 h5ec;
    u16 h5ee;
    u8 pad5f0[0x600 - 0x5f0];
    u16 h600;
    u8 b602;
    u8 pad603;
    u8 b604;
    u8 pad605[0x620 - 0x605];
    s32 f0 : 1;
    s32 f1 : 1;
} G;

typedef struct {
    u8 pad0[0x8];
    s32 st;
} Self;

extern G *gPartyMenu;

extern s32 Battle_AreUnitTextPanelsInactive(void);
extern s32 UiTextPanel_AreAllRegisteredSlotsUnused(void);
extern G *PartyMenu_CreateContext(Self *);
extern void PartyMenu_EnsureSharedWindowTextAllocation(void);
extern void PartyMenu_BuildGroupedUnitEntries(G *);
extern void ItemInfo_RequestUnitViewTransition(u32);
extern s32 PartyMenu_TryShowUnitMessageWindow(u32);
extern void ItemIcon_StartPaletteLoad(s32);
extern void ItemIcon_StartBankLoad(s32, s32);
extern s32 ItemIcon_PollLoads(void);
extern s32 ItemInfo_IsMenuTransitionIdle(void);
extern void PartyMenu_BeginUiResourceLoads(G *);
extern s32 UiResource_AreLoadsComplete(void);
extern void PartyMenu_CreateChildWindows(G *);
extern void PartyMenu_MoveMapViewForLayout(G *, s32);
extern s32 EventScript_IsMapViewMoveDone(void);
extern void Obj_SetCurrentById(s32);
extern void PartyMenu_TryResumeListHitTesting(s32);
extern void PartyMenu_UnloadStoredMessageGroups(G *);
extern void PartyMenu_LoadViewMessageGroups(G *);
extern s32 PartyMenu_AreStoredMessageGroupsLoaded(G *);
extern s32 PartyMenu_ProcessViewRequest(G *);
extern s32 PartyMenu_PollCommandSelectionWindow(G *);
extern s32 PartyMenu_PollSelectedUnitWindowSetup(G *, s32, s32, s32);
extern s32 UiTextPanel_GetStateById(s32);
extern s32 HelpWindow_IsCreated(void);
extern void PartyMenu_TeardownWindowSlots(G *);
extern s32 PartyMenu_PollWindowSlotsAbsent(G *);
extern void PartyMenu_ReleaseSharedWindowTextAllocation(G *);
extern void Obj_DestroyById(s32 *);
extern void PartyMenu_ReleaseTexturesAndLoadedData(G *);
extern void ItemIcon_UnloadSlot(s32);
extern void ItemInfo_RequestMenuRestoreAfterUnitView(void);
extern void MapCursor_SetTilePosition(s32, s32);
extern void PartyMenu_FreeContext(void);

void PartyMenu_StepUnitMenuOverlay(Self *self) {
    G *g = gPartyMenu;
    s32 r;
    switch (self->st) {
    case 3:
        if (Battle_AreUnitTextPanelsInactive() != 0) {
            if (UiTextPanel_AreAllRegisteredSlotsUnused() != 0) {
                g = PartyMenu_CreateContext(self);
                PartyMenu_EnsureSharedWindowTextAllocation();
                PartyMenu_BuildGroupedUnitEntries(g);
                ItemInfo_RequestUnitViewTransition(g->p6c->w0);
                self->st = 0x2f;
            }
        }
        break;
    case 0x2f:
        if (PartyMenu_TryShowUnitMessageWindow(g->p6c->w0) != 0) {
            ItemIcon_StartPaletteLoad(5);
            ItemIcon_StartBankLoad(0, 5);
            ItemIcon_StartBankLoad(1, 5);
            self->st = 4;
        }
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
            g->b602 = 9;
            g->b604 = 4;
            self->st = 7;
        }
        break;
    case 7:
        PartyMenu_MoveMapViewForLayout(g, g->b604);
        self->st = 8;
        break;
    case 8:
        if (EventScript_IsMapViewMoveDone() != 0) {
            if (g->wcc != -1) {
                Obj_SetCurrentById(g->wcc);
            }
            if (g->wc8 != 0) {
                PartyMenu_TryResumeListHitTesting(g->wc8);
                g->wc8 = 0;
            }
            self->st = g->b602;
        }
        break;
    case 9:
        PartyMenu_UnloadStoredMessageGroups(g);
        PartyMenu_LoadViewMessageGroups(g);
        self->st = 10;
        break;
    case 10:
        if (PartyMenu_AreStoredMessageGroupsLoaded(g) != 0) {
            self->st = PartyMenu_ProcessViewRequest(g);
        }
        break;
    case 11:
        self->st = PartyMenu_PollCommandSelectionWindow(g);
        break;
    case 15:
        g->h5ec = g->h5ee;
        g->f1 = 1;
        g->h600 = 1;
        self->st = 9;
        break;
    case 16:
        if (!g->f1) {
            if (g->h600 != 1) {
                g->h5ee = g->h600;
                self->st = 0xf;
            } else {
                g->h5ec = 1;
                self->st = 9;
            }
        }
        break;
    case 17:
        self->st = PartyMenu_PollSelectedUnitWindowSetup(g, self->st, 0xb, 1);
        break;
    case 21:
        self->st = PartyMenu_PollSelectedUnitWindowSetup(g, self->st, 0x10, 0);
        break;
    case 18:
        r = UiTextPanel_GetStateById(0x20);
        if (r == 0 || r >= 5) {
            if (g->p6c != g->p70) {
                g->p6c = g->p70;
                self->st = 0x13;
            } else {
                self->st = 0x13;
            }
        }
        break;
    case 19:
        if (HelpWindow_IsCreated() == 0) {
            PartyMenu_UnloadStoredMessageGroups(g);
            PartyMenu_TeardownWindowSlots(g);
            self->st = 0x14;
        }
        break;
    case 20:
        if (PartyMenu_PollWindowSlotsAbsent(g) != 0) {
            if (PartyMenu_TryShowUnitMessageWindow(g->p6c->w0) != 0) {
                PartyMenu_ReleaseSharedWindowTextAllocation(g);
                Obj_DestroyById(&g->wcc);
                PartyMenu_ReleaseTexturesAndLoadedData(g);
                ItemIcon_UnloadSlot(3);
                ItemIcon_UnloadSlot(0);
                ItemIcon_UnloadSlot(1);
                ItemInfo_RequestMenuRestoreAfterUnitView();
                MapCursor_SetTilePosition(g->p6c->b6e, g->p6c->b6f);
                self->st = 7;
                g->b602 = 0x39;
                g->b604 = 0;
            }
        }
        break;
    case 0x39:
        if (ItemInfo_IsMenuTransitionIdle() != 0) {
            PartyMenu_FreeContext();
            self->st = 2;
        }
        break;
    }
}
