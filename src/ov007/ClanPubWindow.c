#include "resource_load_descriptor.h"
#include "clan_pub.h"

ClanPubWindow *gClanPubWindow;

extern void MI_CpuCopy8(void *source, void *destination, u32 byteCount);
extern void MI_CpuFill8(void *destination, u32 fillValue, u32 byteCount);
extern ClanPubEntry *ClanPub_GetSelectedEntry(ClanPubWindow *window);
extern u32 ClanPub_SetState(ClanPubWindow *window, u32 state);
extern BOOL ClanPub_AreEntryLeadSlotsPopulatedWithStateExclusions(ClanPubWindow *window);

typedef struct ClanPubWidgetEventAccess { u8 kind; u8 p; u16 value; } ClanPubWidgetEventAccess;


extern BOOL MenuWidget_IsReady(u32 widget);
extern void EventScript_SetSceneMode(u32 sceneMode);
extern BOOL EventScript_TryChangeSceneModeFourteenToNine(void);
extern void ClanPub_SuspendMapCursor(ClanPubWindow *a);
extern void ClanPub_ClearListedEntryUnitAssignments(ClanPubWindow *a, u32 b);
extern BOOL SaveData_GetFlag(u32 flagIndex);
extern void SaveData_SetFlag(u32 flagIndex, u32 flagValue);
extern void ClanPub_UpdateUnitStripScrollingEnabled(ClanPubWindow *clanPubWindow, u32 x);
extern BOOL MenuWidget_TryReadContentSelectionResult(u32 menu, ClanPubWidgetEventAccess *resultOut);
extern void ClanPub_HandleUnitScrollInput(ClanPubWindow *window);
extern void MenuWidget_SetInteractionEnabled(u32 widget, u32 enabled);
extern void ClanPub_RequestSelectedEntryUnitSelection(ClanPubWindow *clanPubWindow);
extern void ClanPub_UpdateSelectedEntryUnitStripFlags(ClanPubWindow *clanPubWindow);
extern BOOL MenuWidget_IsEntryInStatesFiveSixEightTenToTwelveOrFourteen(u32 entryId);
extern u32 ClanPub_GetAdjustedRosterCount(ClanPubWindow *window, s32 i);
extern BOOL UiWindow_IsRequestComplete(u32 requestAddress);
extern void UiWindow_DestroyRequest(u32 requestAddress);
extern void ClanPub_ApplyEntryEvaluationResults(ClanPubWindow *clanPubWindow);
extern u32 MenuWidget_DestroyIfClosed(u32 widget);
extern BOOL ResourceLoad_PollEntryDataPairLoads(void);
extern BOOL UnitSelection_IsIdle(void);
extern void MenuWidget_SetListHitTestEnabled(u8 *contentLists, u8 enabled);
extern u32 MenuWidget_CreateMessageRequestHost(u32 requestOperand);
extern BOOL EventScript_GetSceneMode(void);
extern BOOL Graphics_IsLastRequestedScreenFadeComplete(void);
extern void UiObj_HideTree(ClanPubWindow *treeCursor);

u32 ClanPub_ProcessState(ClanPubWindow *window)
{
    ClanPubWidgetEventAccess event;
    u32 requestOperand;
    u32 entryChecksPassed;
    u32 eventKind;
    switch (window->state) {
    case 2:
        if (MenuWidget_IsReady(window->compositeMenu) == 0) {
            break;
        }
        if (window->flags.noRosterUnits == 0) {
            EventScript_SetSceneMode(0xc);
        }
        return window->flags.entryHeaderStage != 0 ? 9 : 4;
    case 3:
        if (EventScript_TryChangeSceneModeFourteenToNine() == 0) {
            break;
        }
        ClanPub_SuspendMapCursor(window);
        gClanPubWindow->flags.alternateCloseResult = 1;
        ClanPub_ClearListedEntryUnitAssignments(window, 0);
        return 0xf;
    case 4:
        if (MenuWidget_IsReady(window->contentLists) == 0) {
            break;
        }
        if (SaveData_GetFlag(0x7a1) == 0) {
            window->pendingMessageKind = 1;
            SaveData_SetFlag(0x7a1, 1);
            return 0xc;
        }
        if (SaveData_GetFlag(0x7a3) == 0 && ClanPub_AreEntryLeadSlotsPopulatedWithStateExclusions(window) != 0) {
            window->pendingMessageKind = 3;
            SaveData_SetFlag(0x7a3, 1);
            return 0xc;
        }
        return 5;
    case 5:
        if (MenuWidget_IsReady(window->contentLists) == 0) {
            break;
        }
        ClanPub_UpdateUnitStripScrollingEnabled(window, 1);
        if (MenuWidget_TryReadContentSelectionResult(window->contentLists, &event) == 0) {
            ClanPub_HandleUnitScrollInput(window);
            break;
        }
        eventKind = event.kind;
        window->eventKind = eventKind;
        switch (eventKind) {
        case 1:
        case 2:
            MenuWidget_SetInteractionEnabled(window->contentLists, 0);
            window->flags.unitSelectionRetryPending = 0;
            return 6;
        case 6:
            window->selectedEntryIndex = event.value;
            ClanPub_RequestSelectedEntryUnitSelection(window);
            ClanPub_UpdateSelectedEntryUnitStripFlags(window);
            break;
        case 7:
            window->selectedEntryIndex = event.value;
            entryChecksPassed = 1;
            MenuWidget_SetInteractionEnabled(window->contentLists, 0);
            window->flags.unitSelectionRetryPending = 0;
            if (MenuWidget_IsEntryInStatesFiveSixEightTenToTwelveOrFourteen(window->entryGroup.entryIds[window->selectedEntryIndex]) != 0) {
                entryChecksPassed = 0;
            } else if (ClanPub_GetAdjustedRosterCount(window, window->selectedEntryIndex) == 0) {
                entryChecksPassed = 0;
            }
            return entryChecksPassed != 0 ? 8 : 6;
        }
        break;
    case 6:
        if (window->messageRequest == 0) {
            break;
        }
        if (UiWindow_IsRequestComplete(window->messageRequest) == 0) {
            break;
        }
        UiWindow_DestroyRequest(window->messageRequest);
        window->messageRequest = 0;
        switch (window->eventKind) {
        case 1:
            if (window->flags.evaluationConfirmed != 0) {
                ClanPub_ApplyEntryEvaluationResults(window);
                return 0xe;
            }
            if (ClanPub_AreEntryLeadSlotsPopulatedWithStateExclusions(window) != 0) {
                if (window->messageChoiceResult == 0) {
                    window->flags.evaluationConfirmed = 1;
                    window->delayCounter = 0xa;
                    return 7;
                }
            }
            break;
        case 2:
            if (window->messageChoiceResult == 0) {
                ClanPub_ClearListedEntryUnitAssignments(window, 1);
                return 0xe;
            }
            break;
        case 7:
            break;
        }
        MenuWidget_SetInteractionEnabled(window->contentLists, 1);
        return 5;
    case 7:
        if (window->delayCounter != 0) {
            window->delayCounter--;
        }
        if (window->delayCounter == 0 && window->eventKind == 1) {
            if (window->flags.evaluationConfirmed != 0) {
                return 6;
            }
        }
        break;
    case 8:
        window->contentLists = MenuWidget_DestroyIfClosed(window->contentLists);
        if (window->contentLists == 0) {
            return 0xa;
        }
        break;
    case 9:
        if (window->flags.entrySlotAssociationsApplied != 0) {
            return 0xa;
        }
        break;
    case 10:
        if (window->flags.entryDataPairLoadsStarted != 0) {
            if (ResourceLoad_PollEntryDataPairLoads() == 0) {
                break;
            }
        }
        if (MenuWidget_IsReady(window->entryHeader) == 0) {
            break;
        }
        if (SaveData_GetFlag(0x7a2) != 0) {
            return 3;
        }
        window->pendingMessageKind = 2;
        SaveData_SetFlag(0x7a2, 1);
        return 0xc;
    case 11:
        window->entryHeader = MenuWidget_DestroyIfClosed(window->entryHeader);
        if (window->entryHeader == 0) {
            return window->flags.alternateCloseResult != 0 ? 0xf : 4;
        }
        break;
    case 12:
        requestOperand = 0xffff;
        switch (window->pendingMessageKind) {
        case 1:
            if (window->flags.noRosterUnits != 0) {
                if (window->delayCounter == 0) {
                    goto set7;
                }
                window->delayCounter--;
                goto end12;
            }
            if (UnitSelection_IsIdle() == 0) {
                goto end12;
            }
set7:
            requestOperand = 0xb007;
            goto end12;
        case 2:
            if (window->delayCounter != 0) {
                window->delayCounter--;
            } else {
                requestOperand = 0xb008;
            }
            break;
        case 3:
            if (window->delayCounter != 0) {
                window->delayCounter--;
            } else {
                requestOperand = 0xb009;
            }
            break;
        }
end12:
        if (requestOperand != 0xffff) {
            if (window->contentLists != 0) {
                MenuWidget_SetListHitTestEnabled((u8 *)window->contentLists, 0);
            }
            window->messageRequestHost = MenuWidget_CreateMessageRequestHost(requestOperand);
            return 0xd;
        }
        break;
    case 13:
        window->messageRequestHost = MenuWidget_DestroyIfClosed(window->messageRequestHost);
        if (window->messageRequestHost == 0) {
            if (window->contentLists != 0) {
                MenuWidget_SetListHitTestEnabled((u8 *)window->contentLists, 1);
            }
            switch (window->pendingMessageKind) {
            case 1:
                MenuWidget_SetInteractionEnabled(window->contentLists, 1);
                return 5;
            case 2:
                return 3;
            case 3:
                MenuWidget_SetInteractionEnabled(window->contentLists, 1);
                return 5;
            }
        }
        break;
    case 14:
        if (EventScript_GetSceneMode() != 0) {
            if (window->flags.noRosterUnits == 0) {
                break;
            }
        }
        return 0xf;
    case 15:
        window->entryHeader = MenuWidget_DestroyIfClosed(window->entryHeader);
        window->contentLists = MenuWidget_DestroyIfClosed(window->contentLists);
        window->compositeMenu = MenuWidget_DestroyIfClosed(window->compositeMenu);
        if (Graphics_IsLastRequestedScreenFadeComplete() == 0) {
            break;
        }
        if (window->entryHeader == 0 && window->contentLists == 0 && window->compositeMenu == 0) {
            UiObj_HideTree(window);
        }
        break;
    }
    return 0;
}

typedef struct {
    u32 kind;
    u32 f4;
    u32 snapshotAddress;
} ClanPubMessageAccess;

extern u8 gClanPubDslResourceKeyStorage[];
extern u8 gClanPubTextureResourceKeyStorage[];

const ResourceLoadDescriptor gClanPubResourceLoadDescriptors[12] = {
    { 1, 255, { 0, 0 }, (u32)gClanPubDslResourceKeyStorage },
    { 3, 5, { 0, 0 }, 0x11 },
    { 3, 5, { 0, 0 }, 0x2d },
    { 3, 5, { 0, 0 }, 0x6 },
    { 3, 5, { 0, 0 }, 0x4 },
    { 3, 5, { 0, 0 }, 0x25 },
    { 4, 6, { 0, 0 }, 0xb },
    { 4, 6, { 0, 0 }, 0xa },
    { 4, 6, { 0, 0 }, 0xc },
    { 4, 6, { 0, 0 }, 0x8 },
    { 4, 6, { 0, 0 }, 0x25 },
    { 2, 255, { 0, 0 }, (u32)gClanPubTextureResourceKeyStorage },
};
extern void ResourceLoad_RequestDestroy(u32 loadGroup);
extern void UiObj_SetRect(ClanPubWindow *object, u32 x, u32 y, u32 width, u32 height);
extern u32 Stub_ReturnZero(ClanPubWindow *a, u32 b);
extern void UiObj_ShowTree(ClanPubWindow *object);
extern void MenuWidget_BuildEntryGroupSummary(u32 entryId, MenuWidgetEntryGroupSummary *summaryOut);
extern void MenuWidget_SetResourceSource(u32 sourceKind);
extern void MenuWidget_SetVariantSelector(u32 variantSelector);
extern void MapCursor_EnsureUpdateAndDrawTasks(void);
extern void MapCursor_StopUpdateAndDrawTasks(void);
extern u32 Task_Create(u32 heapId, void *entryPoint, u32 stackBytes, u32 taskId);
extern void Task_Kill(u32 task);
extern void ClanPub_UpdateSubDisplayTransitionStateTask(void);
extern void ClanPub_DrawSharedSubDisplayTask(void);
extern void ClanPub_UpdateEntries(ClanPubWindow *clanPubWindow);
extern s32 MenuGraphics_RequestUnitSelection(u32 requestedUnit);
extern void ResourceLoad_ReleaseEntryDataPair(void);

u32 ClanPub_HandleMessage(ClanPubWindow *window, ClanPubMessageAccess *message)
{
    switch (message->kind) {
    case 1: {
        ClanPubSnapshot *snapshot = (ClanPubSnapshot *)message->snapshotAddress;
        window->flagsWord = 0;
        window->entryId = message->f4;
        window->pendingMessageKind = 0;
        window->eventKind = 0;
        window->entryCount = 0;
        window->selectedEntryIndex = 0;
        window->requestedUnit = 0;
        window->entryHeader = 0;
        window->compositeMenu = 0;
        window->contentLists = 0;
        window->messageRequest = 0;
        window->messageRequestHost = 0;
        MI_CpuFill8(&window->workingEntry, 0, sizeof(window->workingEntry));
        MI_CpuFill8(window->entries, 0, sizeof(window->entries));
        if (snapshot != 0) {
            window->selectedEntryIndex = snapshot->selectedEntryIndex;
            MI_CpuCopy8(&snapshot->workingEntry, &window->workingEntry, sizeof(window->workingEntry));
            MI_CpuCopy8(snapshot->entries, window->entries, sizeof(window->entries));
            window->flags.entryHeaderStage = snapshot->entryHeaderStage;
            if (window->flags.entryHeaderStage) {
                window->flags.refreshWorkingEntryPending = 1;
            }
        }
        window->resourceLoadHandle = ResourceLoad_Start((u32)gClanPubResourceLoadDescriptors, 0xc, (u32)window);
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
        MenuWidget_BuildEntryGroupSummary(window->entryId, &window->entryGroup);
        if (window->entryGroup.flags.additionalFlag) {
            window->entryGroup.entryCount = 1;
        }
        UiObj_ShowTree(window);
        break;
    case 5:
        ClanPub_UpdateEntries(window);
        ClanPub_SetState(window, 2);
        break;
    case 8: {
        u32 nextState;
        if (window->flags.unitSelectionRetryPending) {
            if (MenuGraphics_RequestUnitSelection(window->requestedUnit) != 0) {
                window->flags.unitSelectionRetryPending = 0;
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
        window->flags.closed = 1;
        break;
    case 2:
        if (window->flags.entryDataPairLoadsStarted) {
            ResourceLoad_ReleaseEntryDataPair();
            window->flags.entryDataPairLoadsStarted = 0;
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

extern void UiObj_Create(u32 objectStorage, u32 size, void *handlerAddress, void *args);

void ClanPub_Create(u32 entryId, u32 snapshotAddress)
{
    u32 args[3];
    if (gClanPubWindow != 0) {
        return;
    }
    args[1] = entryId;
    args[2] = snapshotAddress;
    UiObj_Create(0, sizeof(ClanPubWindow), ClanPub_HandleMessage, args);
}

u8 ClanPub_GetCloseStatus(void)
{
    ClanPubWindow *window = gClanPubWindow;
    if (window == 0) {
        return 1;
    }
    if (window->flags.closed == 0) {
        return 0;
    }
    return window->flags.alternateCloseResult ? 2 : 1;
}

void ClanPub_CopySnapshot(ClanPubSnapshot *snapshot)
{
    if (gClanPubWindow == 0 || snapshot == 0) {
        return;
    }
    MI_CpuFill8(snapshot, 0, sizeof(ClanPubSnapshot));
    snapshot->selectedEntryIndex = gClanPubWindow->selectedEntryIndex;
    snapshot->entryHeaderStage = gClanPubWindow->flags.entryHeaderStage;
    MI_CpuCopy8(&gClanPubWindow->workingEntry, &snapshot->workingEntry, sizeof(snapshot->workingEntry));
    MI_CpuCopy8(gClanPubWindow->entries, snapshot->entries, sizeof(snapshot->entries));
}

extern void UiObj_Destroy(ClanPubWindow *object);

void ClanPub_DestroyIfClosed(void)
{
    ClanPubWindow *window = gClanPubWindow;
    if (window == 0) {
        return;
    }
    if (window->flags.closed == 0) {
        return;
    }
    UiObj_Destroy(window);
}

#pragma opt_strength_reduction off
u8 ClanPub_CopyEntryPrefixes(u32 entryId, ClanPubEntryPrefix *destination, s32 maxEntries)
{
    s32 entryIndex = 0;
    if (gClanPubWindow != 0 && gClanPubWindow->entryId == entryId) {
        goto cond;
body:
        if (entryIndex >= maxEntries) {
            goto done;
        }
        MI_CpuCopy8(&gClanPubWindow->entries[entryIndex].prefix, &destination[entryIndex], sizeof(ClanPubEntryPrefix));
        entryIndex++;
cond:
        if (entryIndex < gClanPubWindow->entryCount) goto body;
    }
done:
    return entryIndex;
}
#pragma opt_strength_reduction reset

u32 ClanPub_AreWindowEntryLeadSlotsPopulatedWithStateExclusions(void)
{
    if (gClanPubWindow == 0) {
        return 0;
    }
    return ClanPub_AreEntryLeadSlotsPopulatedWithStateExclusions(gClanPubWindow);
}

extern u32 gClanPubResourceLookupKeyStorage;
extern u32 ResourceLoad_GetFilePayloadByKey(u32 group, void *k);

u32 ClanPub_GetResource(void)
{
    if (gClanPubWindow == 0) {
        return 0;
    }
    return ResourceLoad_GetFilePayloadByKey(gClanPubWindow->resourceLoadHandle, &gClanPubResourceLookupKeyStorage);
}

void ClanPub_Noop(void)
{
}

extern void ClanPub_ApplyEntrySlotAssociations(ClanPubWindow *clanPubWindow, u32 flag);

void ClanPub_ApplyCurrentEntrySlotAssociations(void)
{
    if (gClanPubWindow == 0) {
        return;
    }
    ClanPub_ApplyEntrySlotAssociations(gClanPubWindow, 0);
    gClanPubWindow->flags.entrySlotAssociationsApplied = 1;
}

void ClanPub_RequestEntryHeaderCloseFromStateThree(void)
{
    ClanPubWindow *window = gClanPubWindow;
    if (window == 0) {
        return;
    }
    if (window->state != 3) {
        return;
    }
    ClanPub_SetState(window, 0xb);
}

u32 ClanPub_CanReadEntrySelectionResult(void)
{
    u32 state;
    if (gClanPubWindow == 0) {
        return 1;
    }
    state = gClanPubWindow->state;
    switch (state) {
    case 3:
    case 0xe:
        return 1;
    }
    return 0;
}

u32 ClanPub_HasEntrySelectionResult(void)
{
    if (gClanPubWindow == 0) {
        return 0;
    }
    return gClanPubWindow->state == 3;
}

u32 ClanPub_GetSelectedEntryIndex(void)
{
    if (gClanPubWindow != 0) {
        return gClanPubWindow->selectedEntryIndex;
    }
    return 0;
}

u32 ClanPub_GetSelectedEntryIndicatorCount(void)
{
    ClanPubWindow *window = gClanPubWindow;
    if (window == 0) {
        return 6;
    }
    return window->entries[window->selectedEntryIndex].prefix.indicatorCount;
}

extern u32 ClanPub_CopyEntrySlots(ClanPubWindow *window, s32 entrySelector, u32 dst, u32 requestedSlotCount);

u32 ClanPub_CopyWorkingEntrySlots(u32 destinationAddress, u32 maxSlots)
{
    u32 slotCount = ClanPub_CopyEntrySlots(gClanPubWindow, -1, destinationAddress, maxSlots);
    if (gClanPubWindow->flags.refreshWorkingEntryPending) {
        ClanPubEntry *selectedEntry = ClanPub_GetSelectedEntry(gClanPubWindow);
        MI_CpuCopy8(selectedEntry, &gClanPubWindow->workingEntry, sizeof(ClanPubEntryPrefix));
        gClanPubWindow->flags.refreshWorkingEntryPending = 0;
    }
    return slotCount;
}

extern void ClanPub_SetEntrySlots(ClanPubWindow *window, s32 entryIndex, u32 src, u32 requestedSlotCount, u32 flag);

void ClanPub_SetWorkingEntrySlots(u32 sourceAddress, u32 slotCount)
{
    if (gClanPubWindow == 0) {
        return;
    }
    ClanPub_SetEntrySlots(gClanPubWindow, -1, sourceAddress, slotCount, 0);
}

extern void ClanPub_BuildEntrySlotEvaluations(ClanPubEntryEvaluation *evaluation, u32 entryId, u32 slotUnits, u32 countInput);

#pragma opt_strength_reduction off
void ClanPub_CopySlotEvaluationCodes(u32 slotValuesAddress, u8 *evaluationCodesOut, s32 slotCount)
{
    ClanPubEntryEvaluation evaluationScratch;
    u8 *evaluationCodeBase;
    s32 slotIndex;
    if (gClanPubWindow == 0) {
        return;
    }
    ClanPub_BuildEntrySlotEvaluations(&evaluationScratch, ClanPub_GetSelectedEntry(gClanPubWindow)->prefix.entryId, slotValuesAddress, slotCount);
    slotIndex = 0;
    evaluationCodeBase = &evaluationScratch.slots[0].evaluationCode;
    goto cond;
body:
    evaluationCodesOut[slotIndex] = evaluationCodeBase[slotIndex * sizeof(ClanPubSlotEvaluation)];
    slotIndex++;
cond:
    if (slotIndex < slotCount) goto body;
}
#pragma opt_strength_reduction reset

u32 MenuWidget_GetUnitPreviewAnimationId(u32 variant)
{
    switch (variant) {
    case 0:
        return 0x19;
    case 1:
        return 1;
    default:
        return 4;
    }
}

#pragma opt_propagation off

#pragma opt_strength_reduction off
u32 ClanPub_HasValueInOtherEntries(u32 slotValue)
{
    ClanPubWindow *entryBase;
    s32 z;
    s32 entryIndex;
    s32 slotIndex;
    ClanPubWindow *window;
    if (slotValue == 0) {
        return 0;
    }
    window = gClanPubWindow;
    if (window == 0) {
        return 0;
    }
    z = entryIndex = 0;
    goto ocond;
obody:
    if (entryIndex != window->selectedEntryIndex) {
        entryBase = (ClanPubWindow *)((u8 *)window + entryIndex * sizeof(ClanPubEntry));
        slotIndex = z;
        goto icond;
ibody:
        if (slotValue == entryBase->entries[0].prefix.slotUnits[slotIndex]) {
            return 1;
        }
        slotIndex++;
icond:
        if (slotIndex < 6) goto ibody;
    }
    entryIndex++;
ocond:
    if (entryIndex < *(volatile u8 *)&window->entryCount) goto obody;
    return 0;
}
#pragma opt_strength_reduction reset

#pragma opt_propagation reset
