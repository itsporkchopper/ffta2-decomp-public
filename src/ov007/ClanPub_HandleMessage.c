#include "types.h"

typedef struct {
    u8 pad0[0x7c];
    u8 state, b7d, eventKind, delayCounter;
    u16 windowId;
    u8 entryCount, selectedEntryIndex;
    u8 pad1[0x88 - 0x84];
    u8 entryGroupId, entryGroupCount;
    u8 pad2[0x9c - 0x8a];
    s32 f9c_0 : 1;
    s32 f9c_1 : 1;
    s32 f9c_rest : 30;
    u32 pad3;
    s32 messageChoiceResult;
    s32 entryDataPairLoadsStarted : 1;
    s32 alternateCloseResult : 1;
    s32 closed : 1;
    s32 unitSelectionRetryPending : 1;
    s32 b4 : 1;
    s32 b5 : 1;
    s32 b6 : 1;
    s32 refreshWorkingEntryPending : 1;
    s32 brest : 24;
    u8 pad4[0x2bc - 0xac];
    u32 requestedUnit, entryHeader, compositeMenu, contentLists, messageRequestHost, messageRequest, resourceLoadHandle, subDisplayTransitionTask, sharedSubDisplayDrawTask;
} ClanPubWindowAccess;

typedef struct {
    u32 kind;
    u32 f4;
    u32 f8;
} ClanPubMessageAccess;

typedef struct {
    u8 selectedEntryIndex;
    u8 pad[3];
    u32 f4;
    u8 workingEntryStorage[0x20];
    u8 entryRecordStorage[0x1f0];
} ClanPubSnapshotAccess;

extern u8 gClanPubResourceLoadDescriptors[];
extern ClanPubWindowAccess *gClanPubWindow;
extern void MI_CpuFill8(void *destination, u32 fillValue, u32 byteCount);
extern void MI_CpuCopy8(void *source, void *destination, u32 byteCount);
extern u32 ResourceLoad_Start(void *descriptors, u32 descriptorCount, void *receiver);
extern void ResourceLoad_RequestDestroy(u32 loadGroup);
extern void UiObj_SetRect(ClanPubWindowAccess *object, u32 x, u32 y, u32 width, u32 height);
extern u32 Stub_ReturnZero(ClanPubWindowAccess *a, u32 b);
extern void UiObj_ShowTree(ClanPubWindowAccess *object);
extern void MenuWidget_BuildEntryGroupSummary(u32 entryId, void *summaryOut);
extern void MenuWidget_SetResourceSource(u32 sourceKind);
extern void MenuWidget_SetVariantSelector(u32 variantSelector);
extern void MapCursor_EnsureUpdateAndDrawTasks(void);
extern void MapCursor_StopUpdateAndDrawTasks(void);
extern u32 Task_Create(u32 heapId, void *entryPoint, u32 stackBytes, u32 taskId);
extern void Task_Kill(u32 task);
extern void ClanPub_UpdateSubDisplayTransitionStateTask(void);
extern void ClanPub_DrawSharedSubDisplayTask(void);
extern void ClanPub_UpdateEntries(ClanPubWindowAccess *clanPubWindow);
extern void ClanPub_SetState(ClanPubWindowAccess *clanPubWindow, u32 state);
extern u32 ClanPub_ProcessState(ClanPubWindowAccess *clanPubWindow);
extern s32 MenuGraphics_RequestUnitSelection(u32 requestedUnit);
extern void ResourceLoad_ReleaseEntryDataPair(void);

u32 ClanPub_HandleMessage(ClanPubWindowAccess *window, ClanPubMessageAccess *message)
{
    switch (message->kind) {
    case 1: {
        ClanPubSnapshotAccess *snapshot = (ClanPubSnapshotAccess *)message->f8;
        *(u32 *)((u8 *)window + 0xa8) = 0;
        window->windowId = message->f4;
        window->b7d = 0;
        window->eventKind = 0;
        window->entryCount = 0;
        window->selectedEntryIndex = 0;
        window->requestedUnit = 0;
        window->entryHeader = 0;
        window->compositeMenu = 0;
        window->contentLists = 0;
        window->messageRequest = 0;
        window->messageRequestHost = 0;
        MI_CpuFill8((u8 *)window + 0xac, 0, 0x20);
        MI_CpuFill8((u8 *)window + 0xcc, 0, 0x1f0);
        if (snapshot != 0) {
            window->selectedEntryIndex = snapshot->selectedEntryIndex;
            MI_CpuCopy8(snapshot->workingEntryStorage, (u8 *)window + 0xac, 0x20);
            MI_CpuCopy8(snapshot->entryRecordStorage, (u8 *)window + 0xcc, 0x1f0);
            window->b4 = snapshot->f4;
            if (window->b4) {
                window->refreshWorkingEntryPending = 1;
            }
        }
        window->resourceLoadHandle = ResourceLoad_Start(gClanPubResourceLoadDescriptors, 0xc, window);
        window->state = 1;
        UiObj_SetRect(window, 0, 0, 0x100, 0xc0);
        MenuWidget_SetResourceSource(2);
        MenuWidget_SetVariantSelector(0);
        MapCursor_EnsureUpdateAndDrawTasks();
        window->subDisplayTransitionTask = Task_Create(3, ClanPub_UpdateSubDisplayTransitionStateTask, 0, 0xa4);
        window->sharedSubDisplayDrawTask = Task_Create(3, ClanPub_DrawSharedSubDisplayTask, 0, 0xa4);
        gClanPubWindow = window;
        break;
    }
    case 7:
        MenuWidget_BuildEntryGroupSummary(window->windowId, &window->entryGroupId);
        if (window->f9c_1) {
            window->entryGroupCount = 1;
        }
        UiObj_ShowTree(window);
        break;
    case 5:
        ClanPub_UpdateEntries(window);
        ClanPub_SetState(window, 2);
        break;
    case 8: {
        u32 nextState;
        if (window->unitSelectionRetryPending) {
            if (MenuGraphics_RequestUnitSelection(window->requestedUnit) != 0) {
                window->unitSelectionRetryPending = 0;
            }
        }
        nextState = ClanPub_ProcessState(window);
        if (nextState != 0) {
            ClanPub_SetState(window, nextState);
        }
        break;
    }
    case 16:
        window->messageChoiceResult = (s16)message->f4;
        break;
    case 17:
        window->messageChoiceResult = -1;
        break;
    case 6:
        window->closed = 1;
        break;
    case 2:
        if (window->entryDataPairLoadsStarted) {
            ResourceLoad_ReleaseEntryDataPair();
            window->entryDataPairLoadsStarted = 0;
        }
        ResourceLoad_RequestDestroy(window->resourceLoadHandle);
        MapCursor_StopUpdateAndDrawTasks();
        if (window->subDisplayTransitionTask != 0) {
            Task_Kill(window->subDisplayTransitionTask);
            window->subDisplayTransitionTask = 0;
        }
        if (window->sharedSubDisplayDrawTask != 0) {
            Task_Kill(window->sharedSubDisplayDrawTask);
            window->sharedSubDisplayDrawTask = 0;
        }
        gClanPubWindow = 0;
        break;
    default:
        return Stub_ReturnZero(window, 0);
    }
    return 0;
}
