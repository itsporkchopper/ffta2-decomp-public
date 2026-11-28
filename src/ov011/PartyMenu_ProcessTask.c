#include "types.h"

typedef struct {
    s32 b0 : 1;
    s32 viewRequestPending : 1;
    s32 unitMessageRefreshPending : 1;
    s32 b3 : 1;
    s32 cancelInputEnabled : 1;
    s32 b5 : 1;
    s32 b6 : 1;
    s32 skipMapViewMoveWait : 1;
    s32 b8 : 1;
    s32 b9 : 1;
    s32 b10 : 1;
    s32 rest : 21;
} PartyMenuContextFlags;

typedef struct {
    void *unit;
    u8 pad4[0x6a];
    u8 tileX;
    u8 tileY;
} PartyMenuEntryAccess;

typedef struct {
    u8 pad0[8];
    void *entryRecords[25];
    PartyMenuEntryAccess *selectedEntryRecord;
    u8 pad70[0xc8 - 0x70];
    s32 listHitTestResumeWindowAddress;
    s32 menuObjectId;
    s32 messageWindowId;
    u8 padd4[0x5ec - 0xd4];
    u16 viewCode;
    u16 requestedViewCode;
    u16 messageId;
    u8 pad5f2[2];
    s32 viewArgument0;
    s32 viewArgument1;
    s32 viewArgument2;
    u16 returnViewCode;
    u8 resumeTaskState;
    u8 savedTaskState;
    u8 mapViewLayoutMode;
    u8 pad605[4];
    s8 selectedEntryIndex;
    u8 pad60a[3];
    u8 requestedUnitType;
    s8 transitionDelayCounter;
    u8 pad60f[3];
    u8 messageWindowFlags;
    u8 pad613[9];
    s32 auxiliaryTask;
    PartyMenuContextFlags fl;
} PartyMenuTaskContextAccess;

typedef struct {
    u8 pad0[8];
    s32 state;
} PartyMenuTaskStateAccess;

extern PartyMenuTaskContextAccess *gPartyMenu;

extern s32 ItemInfo_GetSharedTexturePaletteSource(void);
extern s32 ItemInfo_GetSharedGraphicsData(void);
extern void MapCursor_SetMoveCallback(void *);
extern PartyMenuTaskContextAccess *PartyMenu_CreateContext(PartyMenuTaskStateAccess *);
extern void PartyMenu_ImportUnitListState(void);
extern void PartyMenu_EnsureSharedWindowTextAllocation(PartyMenuTaskContextAccess *);
extern void PartyMenu_BeginUiResourceLoads(PartyMenuTaskContextAccess *);
extern s32 UiResource_AreLoadsComplete(void);
extern s32 FileEntry_AreAllDone(void);
extern void FileEntry_SetReadChunkSize(s32);
extern void PartyMenu_CreateChildWindows(PartyMenuTaskContextAccess *);
extern void PartyMenu_MoveMapViewForLayout(PartyMenuTaskContextAccess *, s32);
extern s32 EventScript_IsMapViewMoveDone(void);
extern void Obj_SetCurrentById(s32);
extern void PartyMenu_UpdateChoiceAvailability(PartyMenuTaskContextAccess *);
extern void PartyMenu_TryResumeListHitTesting(s32);
extern void MapCursor_SetSuspended(s32);
extern void MapCursor_SetMode(s32);
extern s32 PartyMenu_GetEntryMode(void);
extern s32 MenuUnitList_GetEntryNoticeTrigger(void);
extern void PartyMenu_UnloadStoredMessageGroups(PartyMenuTaskContextAccess *);
extern void PartyMenu_LoadViewMessageGroups(PartyMenuTaskContextAccess *);
extern s32 PartyMenu_AreStoredMessageGroupsLoaded(PartyMenuTaskContextAccess *);
extern s32 PartyMenu_ProcessViewRequest(PartyMenuTaskContextAccess *);
extern s32 PartyMenu_TryShowUnitMessageWindow(void *);
extern void PartyMenu_UpdateTextPanel(PartyMenuTaskContextAccess *);
extern void PartyMenu_ShowMessagePanel(PartyMenuTaskContextAccess *, s32);
extern void ItemMenu_SetEquipmentCostTotal(s32);
extern void UiWindow_ShowComparisonNumber(s32, s32);
extern void UiWindow_GetOrCreateNumericWindowWithDefaults(s32);
extern void UiTextPanel_SetGroupOffset(s32, s32, s32);
extern void Graphics_RequestScreenFadeFromFlags(s32, s32, s32);
extern void UiWindow_HideSharedMessageWindow(s32);
extern s32 Graphics_IsLastRequestedScreenFadeComplete(void);
extern s32 Graphics_GetLastRequestedFadeMode(void);
extern s32 PartyMenu_PollCommandSelectionWindow(PartyMenuTaskContextAccess *);
extern s32 PartyMenu_OpenActionMessageWindow(PartyMenuTaskContextAccess *);
extern s32 PartyMenu_PollChoiceTaskState(PartyMenuTaskContextAccess *);
extern s32 PartyMenu_CreateMessageWindow(s32, void *, s32, s32, s32);
extern s32 PartyMenu_PollWindowInput(void *, s32, s32, s32);
extern void UiTextPanel_HideById(s32);
extern void Obj_RequestCloseById(s32);
extern s32 HelpWindow_IsClosed(void);
extern void Sound_PlayMenuEffect(s32);
extern void PartyMenu_ProcessHelpWindowRequest(PartyMenuTaskContextAccess *, s32, s32, s32, s32);
extern s32 HelpWindow_IsReady(void);
extern void PartyMenu_SelectUnitEntry(PartyMenuTaskContextAccess *, void *);
extern void MapCursor_SetTilePosition(s32, s32);
extern void Obj_DestroyById(void *);
extern void HelpWindow_RequestClose(void);
extern s32 MenuTransition_IsIdle(void);
extern s32 ItemInfo_IsDetailTransitioning(void);
extern void PartyMenu_SetEntryMode(s32);
extern s32 PartyMenu_PollSelectedUnitWindowSetup(PartyMenuTaskContextAccess *, s32, s32, s32);
extern s32 UiTextPanel_GetStateById(s32);
extern s32 HelpWindow_IsCreated(void);
extern void PartyMenu_TeardownWindowSlots(PartyMenuTaskContextAccess *);
extern s32 PartyMenu_PollWindowSlotsAbsent(PartyMenuTaskContextAccess *);
extern void PartyMenu_ReleaseSharedWindowTextAllocation(PartyMenuTaskContextAccess *);
extern void PartyMenu_ReleaseTexturesAndLoadedData(PartyMenuTaskContextAccess *);
extern void PartyMenu_FreeContext(void);
extern u32 Pad_GetPressed(void);
extern u32 Pad_GetRepeat(void);
extern u32 Touch_GetFlags(void);
extern s32 MapCursor_GetMode(void);
extern s32 PartyMenu_AreItemInfoTextTransfersComplete(void);
extern s32 Touch_GetPos(u8 *, u8 *);
extern s32 HitRects_HasOtherHitAt(s32, s32, s32);
extern void MapCursor_GetScreenPosition(s16 *, s16 *);
extern s32 UiTextPanel_GetTouchStateById(s32);
extern s32 ItemMenu_GetEquipmentCostTotal(void);
extern void UiWindow_RequestDefaultNumericWindowClose(void);
extern void UiWindow_RequestComparisonNumberClose(void);
extern void PartyMenu_RestoreAllEntryEquipmentSnapshots(PartyMenuTaskContextAccess *);
extern s32 UiWindow_GetSharedMessageWindowState(s32);
extern s32 PartyMenu_HandleUnitCycleInput(PartyMenuTaskContextAccess *, u32, s32);
extern void MenuUnitSprite_DisableAnimationTwentyFiveLooping(PartyMenuEntryAccess *);
extern void MapCursor_GetTilePosition(s16 *, s32, s16 *);
extern void *PartyMenu_FindEntryAtTile(PartyMenuTaskContextAccess *, s32, s32);
extern s32 Unit_GetProperty(void *, s32);
extern void EfxPool_RequestSharedMagicResource(void);
extern void MenuUnitSprite_CreateAnimationFromEntry(PartyMenuEntryAccess *, s32);
extern s32 EfxPool_IsSharedHandleReady(void);
extern s32 PartyMenu_IsSpriteResourceQueueEmpty(void);
extern s32 MenuSpritePalette_CopyBuffer(void);
extern s32 Task_Create(s32, void *, s32, s32);
extern void MenuSpritePalette_PollTintTask(void);
extern void PartyMenu_CommitUnitTypeChangeAndRefreshSprite(void);
extern void EfxPool_CreateTileInstanceFromSharedHandle(s32, s32, void *, PartyMenuTaskContextAccess *);
extern void Sound_PlayMenuHenseiEffect(s32);
extern s32 EfxPool_PollSharedHandleRelease(void);
extern void ItemInfo_RequestRefresh(void);
extern s32 Scene_SwitchSharedWindowTextureResources(s32);
extern void GraphicsHeap_IsSharedTextureHeapEmpty(void);
extern void UiWindow_AdjustDefaultAnimatedNumber(s32);
extern void ItemMenu_AnimateEquipmentCostAdjustment(s32);
extern void PartyMenu_ReconcileEquipmentCounts(PartyMenuTaskContextAccess *);
extern s32 UiWindow_IsDefaultNumberAnimationComplete(void);
extern s32 ItemMenu_PollEquipmentCostAnimation(void);

static inline s32 in_box(s32 pointX, s32 pointY, s32 rectangleLeft, s32 rectangleTop, s32 rectangleWidth, s32 rectangleHeight) {
    s32 rectangleRight = rectangleLeft + rectangleWidth;
    s32 rectangleBottom = rectangleTop + rectangleHeight;
    if (pointX < rectangleLeft || pointX > rectangleRight) return 0;
    if (pointY < rectangleTop || pointY > rectangleBottom) return 0;
    return 1;
}

static inline s32 flag_set(s32 value, s32 mask) {
    switch (value & mask) {
    default: return 1;
    case 0: return 0;
    }
}

void PartyMenu_ProcessTask(PartyMenuTaskStateAccess *task) {
    PartyMenuTaskContextAccess *context = gPartyMenu;
    u16 repeatInputBits;
    u32 pressedInputBits;
    u32 touchFlags;
    s16 cursorTileX, cursorTileY, cursorScreenX, cursorScreenY;
    u8 touchX, touchY;
    void *tileEntry;
    s32 x;

    switch (task->state) {
    case 3:
        if (ItemInfo_GetSharedTexturePaletteSource() == 0) return;
        if (ItemInfo_GetSharedGraphicsData() == 0) return;
        MapCursor_SetMoveCallback(PartyMenu_AreItemInfoTextTransfersComplete);
        context = PartyMenu_CreateContext(task);
        PartyMenu_ImportUnitListState();
        PartyMenu_EnsureSharedWindowTextAllocation(context);
        PartyMenu_BeginUiResourceLoads(context);
        task->state = 6;
        return;
    case 6:
        if (UiResource_AreLoadsComplete() == 0) return;
        if (FileEntry_AreAllDone() == 0) return;
        FileEntry_SetReadChunkSize(0x800);
        PartyMenu_CreateChildWindows(context);
        context->mapViewLayoutMode = 2;
        context->fl.b10 = 1;
        context->resumeTaskState = 0x20;
        task->state = 7;
        return;
    case 7:
        PartyMenu_MoveMapViewForLayout(context, context->mapViewLayoutMode);
        task->state = 8;
        return;
    case 8:
        if (EventScript_IsMapViewMoveDone() == 0) {
            if (context->fl.skipMapViewMoveWait == 0) return;
        }
        context->fl.skipMapViewMoveWait = 0;
        if (context->menuObjectId != -1) {
            Obj_SetCurrentById(context->menuObjectId);
            PartyMenu_UpdateChoiceAvailability(context);
        }
        if (context->listHitTestResumeWindowAddress != 0) {
            PartyMenu_TryResumeListHitTesting(context->listHitTestResumeWindowAddress);
            context->listHitTestResumeWindowAddress = 0;
        }
        task->state = context->resumeTaskState;
        return;
    case 32:
        MapCursor_SetSuspended(1);
        MapCursor_SetMode(4);
        if (PartyMenu_GetEntryMode() == 5) {
            context->messageWindowFlags = 4;
            context->messageId = 0xc35b;
            context->resumeTaskState = 0x22;
        } else if (PartyMenu_GetEntryMode() == 1) {
            context->messageWindowFlags = 4;
            context->messageId = 0xcb93;
            context->resumeTaskState = 0x21;
        } else if (MenuUnitList_GetEntryNoticeTrigger() != 0) {
            context->messageWindowFlags = 4;
            context->messageId = 0xcb9e;
            context->resumeTaskState = 0x22;
        } else {
            context->resumeTaskState = 0x35;
        }
        task->state = 0x1c;
        return;
    case 9:
        PartyMenu_UnloadStoredMessageGroups(context);
        PartyMenu_LoadViewMessageGroups(context);
        task->state = 10;
        return;
    case 10:
        if (PartyMenu_AreStoredMessageGroupsLoaded(context) == 0) return;
        task->state = PartyMenu_ProcessViewRequest(context);
        return;
    case 28:
        if (PartyMenu_TryShowUnitMessageWindow(context->selectedEntryRecord->unit) == 0) return;
        if (PartyMenu_GetEntryMode() == 0 || PartyMenu_GetEntryMode() == 4) {
            PartyMenu_UpdateTextPanel(context);
            PartyMenu_ShowMessagePanel(context, 1);
        }
        if (PartyMenu_GetEntryMode() == 5) {
            ItemMenu_SetEquipmentCostTotal(0);
            UiWindow_ShowComparisonNumber(0, -14);
            UiWindow_GetOrCreateNumericWindowWithDefaults(0);
            UiTextPanel_SetGroupOffset(0, 0, -32);
            PartyMenu_ShowMessagePanel(context, 0);
        }
        Graphics_RequestScreenFadeFromFlags(0x30, 0x10, 0);
        task->state = 0x1e;
        return;
    case 29:
        UiWindow_HideSharedMessageWindow(0);
        Graphics_RequestScreenFadeFromFlags(0x31, 0x10, 0);
        task->state = 0x1e;
        return;
    case 30:
        if (Graphics_IsLastRequestedScreenFadeComplete() == 0) return;
        if (Graphics_GetLastRequestedFadeMode() == 0 && context->menuObjectId != -1) Obj_SetCurrentById(context->menuObjectId);
        task->state = context->resumeTaskState;
        return;
    case 31:
        MapCursor_SetSuspended(1);
        MapCursor_SetMode(4);
        context->resumeTaskState = 0x12;
        task->state = 0x1d;
        return;
    case 11:
        task->state = PartyMenu_PollCommandSelectionWindow(context);
        return;
    case 22:
        if (PartyMenu_AreStoredMessageGroupsLoaded(context) != 0) task->state = 0x17;
        return;
    case 23:
        task->state = PartyMenu_OpenActionMessageWindow(context);
        return;
    case 24:
        task->state = PartyMenu_PollChoiceTaskState(context);
        return;
    case 25:
        context->messageWindowId = PartyMenu_CreateMessageWindow(context->messageId, 0, 0, context->messageWindowFlags, 0);
        task->state = 0x1a;
        return;
    case 26:
        if (PartyMenu_PollWindowInput(&context->messageWindowId, 0, context->messageWindowFlags, 0) != 0) task->state = context->resumeTaskState;
        return;
    case 27:
        UiTextPanel_HideById(0x26);
        UiTextPanel_HideById(0x23);
        MapCursor_SetMode(4);
        Obj_RequestCloseById(context->menuObjectId);
        task->state = 0xb;
        return;
    case 12:
        if (HelpWindow_IsClosed() == 0) return;
        Sound_PlayMenuEffect(0xb);
        context->messageWindowId = PartyMenu_CreateMessageWindow(0xcb75, 0, 0, 1, 0);
        task->state = 0xd;
        return;
    case 13:
        if (PartyMenu_PollWindowInput(&context->messageWindowId, 0, 1, 0) == 0) return;
        PartyMenu_ProcessHelpWindowRequest(context, 1, 0, 1, 1);
        task->state = 0xe;
        return;
    case 14:
        if (HelpWindow_IsReady() == 0) return;
        if (context->menuObjectId != -1) Obj_SetCurrentById(context->menuObjectId);
        task->state = 0xb;
        return;
    case 15:
        context->viewCode = context->requestedViewCode;
        context->fl.viewRequestPending = 1;
        context->returnViewCode = 1;
        context->savedTaskState = task->state;
        task->state = 9;
        return;
    case 16:
        if (context->fl.viewRequestPending != 0) return;
        PartyMenu_UpdateChoiceAvailability(context);
        switch (context->requestedViewCode) {
        case 0xa:
            task->state = 0x1f;
            return;
        case 0xc:
            PartyMenu_SelectUnitEntry(context, context->entryRecords[0]);
            MapCursor_SetTilePosition(context->selectedEntryRecord->tileX, context->selectedEntryRecord->tileY);
            Obj_DestroyById(&context->menuObjectId);
            task->state = 0x24;
            return;
        case 0x14:
            if (context->returnViewCode != 1) {
                context->requestedViewCode = context->returnViewCode;
                context->resumeTaskState = context->savedTaskState;
                task->state = 0x32;
                return;
            }
            HelpWindow_RequestClose();
            context->fl.b0 = 0;
            task->state = 0x33;
            return;
        case 0x15:
            context->requestedViewCode = context->returnViewCode;
            context->resumeTaskState = context->savedTaskState;
            task->state = 0x34;
            return;
        default:
            if (context->returnViewCode != 1) {
                context->requestedViewCode = context->returnViewCode;
                context->resumeTaskState = context->savedTaskState;
            } else {
                context->viewCode = 1;
                context->resumeTaskState = 9;
            }
            task->state = 0x32;
            return;
        }
    case 50:
        if (MenuTransition_IsIdle() == 0) return;
        if (ItemInfo_IsDetailTransitioning() == 0) task->state = context->resumeTaskState;
        return;
    case 51:
        if (MenuTransition_IsIdle() == 0) return;
        if (ItemInfo_IsDetailTransitioning() != 0) return;
        if (HelpWindow_IsClosed() == 0) return;
        context->requestedViewCode = 0;
        UiTextPanel_SetGroupOffset(0, 0, -32);
        PartyMenu_ShowMessagePanel(context, 0);
        context->resumeTaskState = 0x35;
        context->mapViewLayoutMode = 2;
        task->state = 7;
        return;
    case 52:
        if (MenuTransition_IsIdle() == 0) return;
        if (ItemInfo_IsDetailTransitioning() == 0) task->state = context->resumeTaskState;
        return;
    case 33:
        context->resumeTaskState = 0x23;
        task->state = 0x19;
        return;
    case 34:
        context->resumeTaskState = 0x35;
        task->state = 0x19;
        return;
    case 35:
        context->mapViewLayoutMode = 3;
        context->resumeTaskState = 9;
        task->state = 7;
        return;
    case 36:
        if (context->menuObjectId != -1) return;
        if (PartyMenu_TryShowUnitMessageWindow(context->selectedEntryRecord->unit) == 0) return;
        PartyMenu_SetEntryMode(2);
        *(u32 *)&context->fl |= 0x60;
        context->resumeTaskState = 0x35;
        context->mapViewLayoutMode = 2;
        context->viewCode = 1;
        task->state = 7;
        return;
    case 17:
        task->state = PartyMenu_PollSelectedUnitWindowSetup(context, task->state, 0xb, 1);
        return;
    case 21:
        task->state = PartyMenu_PollSelectedUnitWindowSetup(context, task->state, 0x10, 0);
        return;
    case 18:
        x = UiTextPanel_GetStateById(0x20);
        if (x != 0 && x < 5) return;
        task->state = 0x14;
        return;
    case 20:
        if (HelpWindow_IsCreated() != 0) return;
        PartyMenu_UnloadStoredMessageGroups(context);
        PartyMenu_TeardownWindowSlots(context);
        task->state = 0x39;
        return;
    case 57:
        if (PartyMenu_PollWindowSlotsAbsent(context) == 0) return;
        PartyMenu_ReleaseSharedWindowTextAllocation(context);
        Obj_DestroyById(&context->menuObjectId);
        PartyMenu_ReleaseTexturesAndLoadedData(context);
        PartyMenu_FreeContext();
        MapCursor_SetMoveCallback(0);
        task->state = 2;
        return;
    case 55:
        if (PartyMenu_GetEntryMode() == 0 || PartyMenu_GetEntryMode() == 4) {
            context->fl.unitMessageRefreshPending = 1;
            PartyMenu_UpdateTextPanel(context);
            PartyMenu_ShowMessagePanel(context, 1);
        }
        task->state = 0x35;
        return;
    case 53:
        pressedInputBits = Pad_GetPressed();
        repeatInputBits = Pad_GetRepeat() & 0x300;
        touchFlags = Touch_GetFlags();
        if (MapCursor_GetMode() != 5) {
            MapCursor_SetMode(5);
            MapCursor_SetSuspended(0);
        }
        if (PartyMenu_AreItemInfoTextTransfersComplete() == 0) return;
        if (touchFlags & 2) {
            if (Touch_GetPos(&touchX, &touchY) != 0) {
                if (HitRects_HasOtherHitAt(0, touchX, touchY) == 0) {
                    MapCursor_GetScreenPosition(&cursorScreenX, &cursorScreenY);
                    {
                        s32 touchPointX, touchPointY, cursorRectLeft, cursorRectTop, cursorRectRight, cursorRectBottom;
                        s32 insideCursorRect;
                        cursorRectLeft = cursorScreenX - 16;
                        cursorRectTop = cursorScreenY - 8;
                        cursorRectRight = cursorRectLeft + 32;
                        cursorRectBottom = cursorRectTop + 16;
                        touchPointY = touchY;
                        touchPointX = touchX;
                        if (touchPointX < cursorRectLeft || touchPointX > cursorRectRight) insideCursorRect = 0;
                        else if (touchPointY < cursorRectTop || touchPointY > cursorRectBottom) insideCursorRect = 0;
                        else insideCursorRect = 1;
                        if (insideCursorRect) pressedInputBits = 1;
                    }
                } else if (UiTextPanel_GetTouchStateById(0x23) == 3) {
                    pressedInputBits = 0x400;
                } else if (UiTextPanel_GetTouchStateById(0x26) == 3) {
                    pressedInputBits = 2;
                }
            }
        }
        if (pressedInputBits & 0x400) {
            if (PartyMenu_GetEntryMode() == 0 || PartyMenu_GetEntryMode() == 4) {
                if (context->fl.b8 != 0) {
                    Sound_PlayMenuEffect(0xa);
                    return;
                }
                Sound_PlayMenuEffect(1);
                context->requestedViewCode = 0x13;
                context->viewArgument0 = -1;
                context->viewArgument1 = -1;
                context->viewArgument2 = -1;
                UiWindow_HideSharedMessageWindow(0);
                UiTextPanel_HideById(0x23);
                UiTextPanel_HideById(0x26);
                MapCursor_SetMode(4);
                MapCursor_SetSuspended(1);
                task->state = 0xf;
                return;
            }
        }
        if (pressedInputBits & 2) {
            if (context->fl.cancelInputEnabled == 0) {
                Sound_PlayMenuEffect(0xa);
                return;
            }
            Sound_PlayMenuEffect(4);
            if (PartyMenu_GetEntryMode() == 5) {
                if (ItemMenu_GetEquipmentCostTotal() != 0) {
                    context->requestedViewCode = 0x14;
                    task->state = 0x17;
                    return;
                }
                UiTextPanel_HideById(0x26);
                UiWindow_RequestDefaultNumericWindowClose();
                UiWindow_RequestComparisonNumberClose();
                PartyMenu_RestoreAllEntryEquipmentSnapshots(context);
                task->state = 0x1f;
                return;
            }
            task->state = 0x1f;
            return;
        }
        if (pressedInputBits & 1) {
            x = UiWindow_GetSharedMessageWindowState(0);
            if (x == 0 || (u32)(x - 3) <= 1) {
                context->fl.unitMessageRefreshPending = 0;
                if (x == 0) context->fl.unitMessageRefreshPending = 1;
                MapCursor_SetMode(4);
                PartyMenu_SelectUnitEntry(context, context->entryRecords[context->selectedEntryIndex]);
                MenuUnitSprite_DisableAnimationTwentyFiveLooping(context->selectedEntryRecord);
                task->state = 0x36;
                return;
            }
        } else {
            if (PartyMenu_HandleUnitCycleInput(context, repeatInputBits, 0) == 0x11) {
                MapCursor_SetTilePosition(context->selectedEntryRecord->tileX, context->selectedEntryRecord->tileY);
                context->fl.unitMessageRefreshPending = 1;
            }
        }
        MapCursor_GetTilePosition(&cursorTileX, 0, &cursorTileY);
        tileEntry = PartyMenu_FindEntryAtTile(context, (u8)cursorTileX, (u8)cursorTileY);
        if (tileEntry != context->selectedEntryRecord) context->fl.unitMessageRefreshPending = 1;
        if (tileEntry != 0 && context->fl.unitMessageRefreshPending != 0) {
            if (PartyMenu_TryShowUnitMessageWindow(*(void **)tileEntry) != 0) {
                PartyMenu_SelectUnitEntry(context, tileEntry);
                context->fl.unitMessageRefreshPending = 0;
            }
        }
        if (tileEntry != 0) return;
        UiWindow_HideSharedMessageWindow(0);
        return;
    case 54:
        if (context->fl.unitMessageRefreshPending != 0) {
            if (PartyMenu_TryShowUnitMessageWindow(context->selectedEntryRecord->unit) != 0) context->fl.unitMessageRefreshPending = 0;
        }
        if (context->fl.unitMessageRefreshPending != 0) return;
        MapCursor_SetTilePosition(context->selectedEntryRecord->tileX, context->selectedEntryRecord->tileY);
        if (PartyMenu_GetEntryMode() == 5 && flag_set(Unit_GetProperty(context->selectedEntryRecord->unit, 8), 0x200)) {
            Sound_PlayMenuEffect(0xb);
            context->messageWindowFlags = 1;
            context->messageWindowId = PartyMenu_CreateMessageWindow(0xcb75, 0, 0, context->messageWindowFlags, 0);
            context->resumeTaskState = 0x35;
            task->state = 0x1a;
            return;
        }
        context->viewCode = 1;
        context->mapViewLayoutMode = 1;
        context->fl.skipMapViewMoveWait = 1;
        task->state = 0x38;
        UiTextPanel_HideById(0x26);
        return;
    case 56:
        if (UiTextPanel_GetStateById(0x26) != 0) return;
        context->resumeTaskState = 9;
        task->state = 7;
        return;
    case 37:
        MapCursor_SetSuspended(1);
        context->mapViewLayoutMode = 0;
        PartyMenu_MoveMapViewForLayout(context, 0);
        UiWindow_HideSharedMessageWindow(0);
        task->state = 0x26;
        return;
    case 38:
        if (EventScript_IsMapViewMoveDone() == 0) return;
        if (UiWindow_GetSharedMessageWindowState(0) != 0) return;
        Obj_DestroyById(&context->menuObjectId);
        PartyMenu_TeardownWindowSlots(context);
        task->state = 0x27;
        return;
    case 39:
        if (PartyMenu_PollWindowSlotsAbsent(context) == 0) return;
        Scene_SwitchSharedWindowTextureResources(0);
        PartyMenu_ReleaseSharedWindowTextAllocation(context);
        PartyMenu_ReleaseTexturesAndLoadedData(context);
        GraphicsHeap_IsSharedTextureHeapEmpty();
        task->state = 0x28;
        return;
    case 40:
        EfxPool_RequestSharedMagicResource();
        MenuUnitSprite_CreateAnimationFromEntry(context->selectedEntryRecord, context->requestedUnitType);
        task->state = 0x29;
        return;
    case 41:
        if (EfxPool_IsSharedHandleReady() == 0) return;
        if (PartyMenu_IsSpriteResourceQueueEmpty() == 0) return;
        if (MenuSpritePalette_CopyBuffer() == 0) return;
        context->auxiliaryTask = Task_Create(5, MenuSpritePalette_PollTintTask, 0, 0xa9);
        EfxPool_CreateTileInstanceFromSharedHandle(context->selectedEntryRecord->tileX, context->selectedEntryRecord->tileY, PartyMenu_CommitUnitTypeChangeAndRefreshSprite, context);
        Sound_PlayMenuHenseiEffect(4);
        task->state = 0x2a;
        return;
    case 42:
        if (EfxPool_PollSharedHandleRelease() == 0) return;
        if (context->auxiliaryTask == 0) task->state = 0x2b;
        return;
    case 43:
        ItemInfo_RequestRefresh();
        task->state = 0x2c;
        return;
    case 44:
        if (Scene_SwitchSharedWindowTextureResources(1) == 0) return;
        PartyMenu_BeginUiResourceLoads(context);
        task->state = 0x2d;
        return;
    case 45:
        if (UiResource_AreLoadsComplete() == 0) return;
        PartyMenu_EnsureSharedWindowTextAllocation(context);
        PartyMenu_CreateChildWindows(context);
        task->state = 0x2e;
        return;
    case 46:
        if (PartyMenu_TryShowUnitMessageWindow(context->selectedEntryRecord->unit) == 0) return;
        context->requestedViewCode = 6;
        MapCursor_SetSuspended(0);
        MapCursor_SetMode(4);
        context->mapViewLayoutMode = 1;
        context->resumeTaskState = 0xf;
        task->state = 7;
        return;
    case 47:
        UiWindow_AdjustDefaultAnimatedNumber(-ItemMenu_GetEquipmentCostTotal());
        ItemMenu_AnimateEquipmentCostAdjustment(-ItemMenu_GetEquipmentCostTotal());
        PartyMenu_ReconcileEquipmentCounts(context);
        context->transitionDelayCounter = 0x20;
        task->state = 0x31;
        return;
    case 49: {
        s32 defaultNumberAnimationComplete = UiWindow_IsDefaultNumberAnimationComplete();
        s32 equipmentCostAnimationComplete = ItemMenu_PollEquipmentCostAnimation();
        if (defaultNumberAnimationComplete == 0 || equipmentCostAnimationComplete == 0) return;
        if (context->transitionDelayCounter > 0) {
            context->transitionDelayCounter = context->transitionDelayCounter - 1;
            return;
        }
        UiTextPanel_HideById(0x26);
        UiWindow_RequestDefaultNumericWindowClose();
        UiWindow_RequestComparisonNumberClose();
        task->state = 0x1f;
        return;
    }
    case 48:
        PartyMenu_RestoreAllEntryEquipmentSnapshots(context);
        UiTextPanel_HideById(0x26);
        UiWindow_RequestDefaultNumericWindowClose();
        UiWindow_RequestComparisonNumberClose();
        task->state = 0x1f;
        break;
    }
}
