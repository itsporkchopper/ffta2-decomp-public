#include "party_menu.h"

typedef struct {
    u32 unit;
    u8 pad4[0x6e - 4];
    u8 tileX;
    u8 tileY;
} PartyMenuGroupedUnitEntryView;

typedef struct {
    u8 pad0[0x8];
    s32 state;
} PartyMenuOverlayTaskView;

extern s32 Battle_AreUnitTextPanelsInactive(void);
extern s32 UiTextPanel_AreAllRegisteredSlotsUnused(void);
extern PartyMenuContext *PartyMenu_CreateContext(u32 *task);
extern void PartyMenu_EnsureSharedWindowTextAllocation(PartyMenuContext *context);
extern void PartyMenu_BuildGroupedUnitEntries(PartyMenuContext *);
extern void ItemInfo_RequestUnitViewTransition(u32);
extern s32 PartyMenu_TryShowUnitMessageWindow(u32);
extern void ItemIcon_StartPaletteLoad(s32);
extern void ItemIcon_StartBankLoad(s32, s32);
extern s32 ItemIcon_PollLoads(void);
extern s32 ItemInfo_IsMenuTransitionIdle(void);
extern void PartyMenu_BeginUiResourceLoads(PartyMenuContext *);
extern s32 UiResource_AreLoadsComplete(void);
extern void PartyMenu_CreateChildWindows(PartyMenuContext *);
extern void PartyMenu_MoveMapViewForLayout(PartyMenuContext *, s32);
extern s32 EventScript_IsMapViewMoveDone(void);
extern void Obj_SetCurrentById(s32);
extern void PartyMenu_TryResumeListHitTesting(struct PartyMenuListWindow *);
extern void PartyMenu_UnloadStoredMessageGroups(PartyMenuContext *);
extern void PartyMenu_LoadViewMessageGroups(PartyMenuContext *);
extern s32 PartyMenu_AreStoredMessageGroupsLoaded(PartyMenuContext *);
extern s32 PartyMenu_ProcessViewRequest(PartyMenuContext *);
extern s32 PartyMenu_PollCommandSelectionWindow(PartyMenuContext *);
extern s32 PartyMenu_PollSelectedUnitWindowSetup(PartyMenuContext *, s32, u8, s32);
extern s32 UiTextPanel_GetStateById(s32);
extern s32 HelpWindow_IsCreated(void);
extern void PartyMenu_TeardownWindowSlots(PartyMenuContext *);
extern s32 PartyMenu_PollWindowSlotsAbsent(PartyMenuContext *);
extern void PartyMenu_ReleaseSharedWindowTextAllocation(PartyMenuContext *);
extern void Obj_DestroyById(s32 *);
extern void PartyMenu_ReleaseTexturesAndLoadedData(PartyMenuContext *);
extern void ItemIcon_UnloadSlot(s32);
extern void ItemInfo_RequestMenuRestoreAfterUnitView(void);
extern void MapCursor_SetTilePosition(s32, s32);
extern void PartyMenu_FreeContext(void);

void PartyMenu_StepUnitMenuOverlay(PartyMenuOverlayTaskView *self) {
    PartyMenuContext *context = gPartyMenu;
    s32 panelState;
    switch (self->state) {
    case 3:
        if (Battle_AreUnitTextPanelsInactive() != 0) {
            if (UiTextPanel_AreAllRegisteredSlotsUnused() != 0) {
                context = PartyMenu_CreateContext((u32 *)self);
                PartyMenu_EnsureSharedWindowTextAllocation(context);
                PartyMenu_BuildGroupedUnitEntries(context);
                ItemInfo_RequestUnitViewTransition(((PartyMenuGroupedUnitEntryView *)context->selectedEntry)->unit);
                self->state = 0x2f;
            }
        }
        break;
    case 0x2f:
        if (PartyMenu_TryShowUnitMessageWindow(((PartyMenuGroupedUnitEntryView *)context->selectedEntry)->unit) != 0) {
            ItemIcon_StartPaletteLoad(5);
            ItemIcon_StartBankLoad(0, 5);
            ItemIcon_StartBankLoad(1, 5);
            self->state = 4;
        }
        break;
    case 4:
        if (ItemIcon_PollLoads() != 0) {
            if (ItemInfo_IsMenuTransitionIdle() != 0) {
                self->state = 5;
            }
        }
        break;
    case 5:
        PartyMenu_BeginUiResourceLoads(context);
        self->state = 6;
        break;
    case 6:
        if (UiResource_AreLoadsComplete() != 0) {
            PartyMenu_CreateChildWindows(context);
            context->resumeTaskState = 9;
            context->mapViewLayoutMode = 4;
            self->state = 7;
        }
        break;
    case 7:
        PartyMenu_MoveMapViewForLayout(context, context->mapViewLayoutMode);
        self->state = 8;
        break;
    case 8:
        if (EventScript_IsMapViewMoveDone() != 0) {
            if (context->menuObjectId != -1) {
                Obj_SetCurrentById(context->menuObjectId);
            }
            if (context->hitTestResumeWindow != 0) {
                PartyMenu_TryResumeListHitTesting(context->hitTestResumeWindow);
                context->hitTestResumeWindow = 0;
            }
            self->state = context->resumeTaskState;
        }
        break;
    case 9:
        PartyMenu_UnloadStoredMessageGroups(context);
        PartyMenu_LoadViewMessageGroups(context);
        self->state = 10;
        break;
    case 10:
        if (PartyMenu_AreStoredMessageGroupsLoaded(context) != 0) {
            self->state = PartyMenu_ProcessViewRequest(context);
        }
        break;
    case 11:
        self->state = PartyMenu_PollCommandSelectionWindow(context);
        break;
    case 15:
        context->viewCode = context->requestedViewCode;
        context->flags.viewRequestPending = 1;
        context->returnViewCode = 1;
        self->state = 9;
        break;
    case 16:
        if (!context->flags.viewRequestPending) {
            if (context->returnViewCode != 1) {
                context->requestedViewCode = context->returnViewCode;
                self->state = 0xf;
            } else {
                context->viewCode = 1;
                self->state = 9;
            }
        }
        break;
    case 17:
        self->state = PartyMenu_PollSelectedUnitWindowSetup(context, self->state, 0xb, 1);
        break;
    case 21:
        self->state = PartyMenu_PollSelectedUnitWindowSetup(context, self->state, 0x10, 0);
        break;
    case 18:
        panelState = UiTextPanel_GetStateById(0x20);
        if (panelState == 0 || panelState >= 5) {
            if (context->selectedEntry != context->initialSelectedEntry) {
                context->selectedEntry = context->initialSelectedEntry;
                self->state = 0x13;
            } else {
                self->state = 0x13;
            }
        }
        break;
    case 19:
        if (HelpWindow_IsCreated() == 0) {
            PartyMenu_UnloadStoredMessageGroups(context);
            PartyMenu_TeardownWindowSlots(context);
            self->state = 0x14;
        }
        break;
    case 20:
        if (PartyMenu_PollWindowSlotsAbsent(context) != 0) {
            if (PartyMenu_TryShowUnitMessageWindow(((PartyMenuGroupedUnitEntryView *)context->selectedEntry)->unit) != 0) {
                PartyMenu_ReleaseSharedWindowTextAllocation(context);
                Obj_DestroyById(&context->menuObjectId);
                PartyMenu_ReleaseTexturesAndLoadedData(context);
                ItemIcon_UnloadSlot(3);
                ItemIcon_UnloadSlot(0);
                ItemIcon_UnloadSlot(1);
                ItemInfo_RequestMenuRestoreAfterUnitView();
                MapCursor_SetTilePosition(((PartyMenuGroupedUnitEntryView *)context->selectedEntry)->tileX, ((PartyMenuGroupedUnitEntryView *)context->selectedEntry)->tileY);
                self->state = 7;
                context->resumeTaskState = 0x39;
                context->mapViewLayoutMode = 0;
            }
        }
        break;
    case 0x39:
        if (ItemInfo_IsMenuTransitionIdle() != 0) {
            PartyMenu_FreeContext();
            self->state = 2;
        }
        break;
    }
}
