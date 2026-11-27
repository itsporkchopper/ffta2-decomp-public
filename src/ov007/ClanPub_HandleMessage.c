#include "types.h"

typedef struct {
    u8 pad0[0x7c];
    u8 state, b7d, eventKind, delayCounter;
    u16 windowId;
    u8 entryCount, selectedEntryIndex;
    u8 pad1[0x88 - 0x84];
    u8 b88, b89;
    u8 pad2[0x9c - 0x8a];
    s32 f9c_0 : 1;
    s32 f9c_1 : 1;
    s32 f9c_rest : 30;
    u32 pad3;
    s32 fa4;
    s32 b0 : 1;
    s32 alternateCloseResult : 1;
    s32 closed : 1;
    s32 b3 : 1;
    s32 b4 : 1;
    s32 b5 : 1;
    s32 b6 : 1;
    s32 refreshWorkingEntryPending : 1;
    s32 brest : 24;
    u8 pad4[0x2bc - 0xac];
    u32 f2bc, f2c0, f2c4, f2c8, f2cc, f2d0, resourceLoadHandle, f2d8, f2dc;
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
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void MI_CpuCopy8(void *src, void *dst, u32 n);
extern u32 ResourceLoad_Start(void *a, u32 b, void *c);
extern void ResourceLoad_RequestDestroy(u32 a);
extern void UiObj_SetRect(ClanPubWindowAccess *a, u32 b, u32 c, u32 d, u32 e);
extern u32 Stub_ReturnZero(ClanPubWindowAccess *a, u32 b);
extern void UiObj_ShowTree(ClanPubWindowAccess *a);
extern void MenuWidget_BuildEntryGroupSummary(u32 a, void *b);
extern void MenuWidget_SetResourceSource(u32 a);
extern void MenuWidget_SetVariantSelector(u32 a);
extern void MapCursor_EnsureUpdateAndDrawTasks(void);
extern void MapCursor_StopUpdateAndDrawTasks(void);
extern u32 Task_Create(u32 a, void *b, u32 c, u32 d);
extern void Task_Kill(u32 a);
extern void ClanPub_UpdateSubDisplayTransitionStateTask(void);
extern void ClanPub_DrawSharedSubDisplayTask(void);
extern void ClanPub_UpdateEntries(ClanPubWindowAccess *a);
extern void ClanPub_SetState(ClanPubWindowAccess *a, u32 b);
extern u32 ClanPub_ProcessState(ClanPubWindowAccess *a);
extern s32 MenuGraphics_RequestUnitSelection(u32 a);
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
        window->f2bc = 0;
        window->f2c0 = 0;
        window->f2c4 = 0;
        window->f2c8 = 0;
        window->f2d0 = 0;
        window->f2cc = 0;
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
        window->f2d8 = Task_Create(3, ClanPub_UpdateSubDisplayTransitionStateTask, 0, 0xa4);
        window->f2dc = Task_Create(3, ClanPub_DrawSharedSubDisplayTask, 0, 0xa4);
        gClanPubWindow = window;
        break;
    }
    case 7:
        MenuWidget_BuildEntryGroupSummary(window->windowId, &window->b88);
        if (window->f9c_1) {
            window->b89 = 1;
        }
        UiObj_ShowTree(window);
        break;
    case 5:
        ClanPub_UpdateEntries(window);
        ClanPub_SetState(window, 2);
        break;
    case 8: {
        u32 nextState;
        if (window->b3) {
            if (MenuGraphics_RequestUnitSelection(window->f2bc) != 0) {
                window->b3 = 0;
            }
        }
        nextState = ClanPub_ProcessState(window);
        if (nextState != 0) {
            ClanPub_SetState(window, nextState);
        }
        break;
    }
    case 16:
        window->fa4 = (s16)message->f4;
        break;
    case 17:
        window->fa4 = -1;
        break;
    case 6:
        window->closed = 1;
        break;
    case 2:
        if (window->b0) {
            ResourceLoad_ReleaseEntryDataPair();
            window->b0 = 0;
        }
        ResourceLoad_RequestDestroy(window->resourceLoadHandle);
        MapCursor_StopUpdateAndDrawTasks();
        if (window->f2d8 != 0) {
            Task_Kill(window->f2d8);
            window->f2d8 = 0;
        }
        if (window->f2dc != 0) {
            Task_Kill(window->f2dc);
            window->f2dc = 0;
        }
        gClanPubWindow = 0;
        break;
    default:
        return Stub_ReturnZero(window, 0);
    }
    return 0;
}
