#include "resource_load_descriptor.h"
#include "entry_data.h"
#include "pad.h"
#include "menu_widget_flow.h"

/* The object is 8 bytes (window, data). The view is declared 16 bytes: mwccarm
   treats accesses in the upper half of a sized object as possibly aliased, and
   MenuWidget_EnterTimedEntryFlowState only matches with the data pointer in the
   lower half; the other members match either way. */
typedef struct {
    MenuWidgetTimedEntryFlowWindow *window;
    MenuWidgetTimedEntryFlowData *data;
    u8 declaredSizePadding[8];
} MenuWidgetTimedEntryFlowState;

extern MenuWidgetTimedEntryFlowState gMenuWidgetTimedEntryFlowState;
typedef struct { u16 messageIdOverride; u16 pada; u32 fl0 : 1; u32 fl1 : 1; u32 pad : 30; } TimedMessageHostOptions;
typedef struct { u32 listSelectionSteppingEnabled : 1; u32 pad : 31; } CompositeMenuInputOptions;
typedef struct { u8 resultCode; u8 resultDetailCode; u16 selectedValue; } MenuWidgetFlowResultView;
typedef struct { u32 b0 : 1; u32 rest : 31; } TimedFlowCreationControlBits;
typedef struct { u32 sizeMode, verticalAnchorMode, transitionMode, frameStyle; u16 xPlacementOperand, yPlacementOperand; u32 f14, titleSelector, revealDelayMode; TimedFlowCreationControlBits creationControlBits; u16 messageId, p26; u32 callbackHostAddress; u16 advanceButtonMask, p2e; u32 requestControlBits; } TimedFlowMessageRequestParametersView;
struct UiRequestOpenStatePrefixView;
extern s32 UiWindow_IsDefaultNumericWindowPresent(void *);
extern void UiWindow_GetOrCreateNumericWindowWithDefaults(s32);
extern void UiWindow_SetDefaultNumericWindowDrawPriority(s32);
extern void MenuWidget_BuildPackedChoiceAvailabilityList(MenuWidgetPackedChoiceTable *);
extern u32 MenuWidget_IsPackedChoiceAvailableWithoutEntryReference(s32);
extern u8 gMenuWidgetTimedEntryRequirementMessagePresetStorage[][3];
extern char abs_0000b00a[];
extern char abs_0000b05f[];
extern char abs_0000aff1[];
extern void MI_CpuFill8(void *, u32, u32);
extern void *MenuWidget_CreateTimedMessageHost(s32, void *);
extern void MenuWidget_SetNestedListHitTestEnabled(void *, s32);
extern void *MenuWidget_CreateMessageRequestHost(u32);
extern void *MenuWidget_CreatePackedChoiceHost(u32, MenuWidgetPackedChoiceTable *, void *);
extern s32 MenuWidget_GetPackedChoiceCodeByType(MenuWidgetPackedChoiceTable *, u32);
extern void MenuWidget_RequestMessageHostClose(void *);
extern void MenuWidget_Dismiss(void *);
extern void *MenuWidget_CreateListSelectionHost(u32, MenuWidgetListSelectionWorkspace *, u32);
extern void MenuWidget_CloseTree(void *);
extern void *MenuWidget_CreateCompositeMenu(u32, u32, void *, u32);
extern s32 MenuWidget_BuildEntryGroupDisplayData(u32, MenuWidgetEntryGroupDisplayData *, s32);
extern void Text_SetEntryDetailSubstitutions(MenuWidgetEntryGroupDisplayData *);
extern void UiWindow_RequestDefaultNumericWindowClose(void);
extern void MenuWidget_SetTimedMessageHostMessageId(void *, u32);
extern void MenuWidget_SetTimedMessageHostPreset(void *, s32);
extern void Sound_PlayMenuEffect(s32);
extern void Graphics_RequestScreenFade(s32, s32, s32, s32);
extern s32 MenuWidget_AdvanceTimedMessageHostPage(void *);
extern void MenuWidget_StartEntryGroupDayCountdownThunk(u32, u32);
extern void MenuWidget_ClearEntryGroupMappingsAndResetCountdownThunk(u32);
extern u32 SaveData_GetFlag(s32);
extern s32 MenuWidget_GetListPresetVisibleRowCount(s32);
extern void MenuWidget_MapTouchHitToPadInput(void *, u16 *, u16 *, s32);
extern u32 MenuWidget_ReadTimedMessageHostResult(void *, void *);
extern void SaveData_SetFlag(s32, s32);
extern void *MenuWidget_DestroyIfClosed(void *);
extern void MenuWidget_SetInteractionEnabled(void *, s32);
extern u32 MenuWidget_IsTimedMessageHostOpen(void *);
extern u32 MenuWidget_TryReadPackedChoiceHostResult(void *, void *);
extern u32 MenuWidget_FindPackedChoiceType(MenuWidgetPackedChoiceTable *, u32);
extern void *MenuWidget_DestroyTimedMessageHostIfClosed(void *);
extern u32 MenuWidget_IsReady(void *);
extern u32 MenuWidget_TryReadContentSelectionResult(void *, void *);
extern void MenuWidget_CopyListSelectionSnapshot(void *, MenuWidgetListSelectionSnapshot *);
extern u32 MenuWidget_IsCompositeContentRefreshIdle(void *);
extern void MenuWidget_SetCompositeInputEnabled(void *, s32);
extern void MenuWidget_TryCopyCompositePageSelection(void *, void *);
extern u32 MenuWidget_CanChangeCompositeEntry(void *);
extern void MenuWidget_ReconfigureCompositeMenu(void *, u32, u32, void *);
extern void UiWindow_AdjustDefaultAnimatedNumber(s32);
extern void Inventory_AdjustQuantity(u32, s32);
extern BOOL UiWindow_IsDefaultNumberAnimationComplete(void);
extern u32 UiWindow_IsRequestComplete(void *);
extern void UiWindow_DestroyRequest(void *);
extern void *UiWindow_CreateMessageRequest(u32 requestCreationData);
extern void UiWindow_OpenRequest(struct UiRequestOpenStatePrefixView *request);
extern s32 UiWindow_GetDefaultNumericWindowState(void);
extern u32 Graphics_IsLastRequestedScreenFadeComplete(void);
extern u8 gMenuWidgetTimedEntryFlowLayoutLoadKeyStorage[];
extern void ResourceHeap_Shutdown(void);
extern void ResourceHeap_InitCompactLayout(void);
extern void ResourceHeap_InitDefaultLayout(void);
extern void ResourceLoad_RequestDestroy(u32);
extern void UiObj_SetRect(void *, s32, s32, s32, s32);
extern s32 Stub_ReturnZero(void *, s32);
extern void UiObj_ShowTree(void *);
extern void UiObj_Destroy(void *);
extern void MenuWidget_SetResourceSource(s32);
extern void MenuWidget_SetVariantSelector(s32);
extern void MenuWidget_SetEntryFlowMode(s32);
extern void MenuWidget_RefreshAllEntryConditionStates(void);
extern s32 MenuWidget_GroupHasEntryInStatesSevenEightOrTwelve(u32);
extern void UiObj_Create(s32, s32, void *, s32);
extern void UiObj_RequestDestroy(void *);
extern const u8 gMenuWidgetTimedEntryFlowLayoutKeyStorage[];
extern s32 ResourceLoad_GetFilePayloadByKey(u32, const u8 *);
extern s32 MenuWidget_FindPackedChoiceTypeByKey(MenuWidgetPackedChoiceTable *, u32);
extern u8 gMenuWidgetHostListHelpLayoutKeyStorage[];
extern u32 gUiWindowSharedHelpLayoutResource;
extern const u8 gMenuWidgetHostListInitialStateTemplate[];
extern s32 EventScript_GetOverlayLoadHandshakeState(void);
extern void Overlay_LoadSlot(u32);
extern u32 UiLayout_Load(const u8 *, s32);
extern s32 MsgGroup_GetLoadState(s32);
extern void Msg_LoadGroup(s32, s32, s32);
extern s32 EventScript_IsQueueActive(void);
extern void MenuWidget_SetTextContentListGate(s32);
extern void MenuWidget_SetMessageImageListBuiltFlag(s32);
extern void Mem_Free(void *);
extern void UiTextPanel_ReleaseGroup(void);
extern void UiResource_FreeLoadedData(u32);
extern void MsgGroup_Unload(s32);
extern void UiTextPanel_SetGroupOffset(s32, s32, s32);
extern void Overlay_UnloadCurrent(void);
extern void Graphics_SetNextScreenFadeSuppressed(s32, s32);
extern void EventScript_StartQueuedModeScript(s32);
extern s32 MenuGraphics_BeginSharedSubDisplaySetup(void);
extern void MenuGraphics_StartSubDisplayMessageTransition(u32);
extern void EventScript_SetOverlayLoadHandshakeState(s32);
extern s32 MenuGraphics_PollSharedResourceFadeIn(void);
extern void ClanPub_Create(u32, u32);
extern u8 ClanPub_GetCloseStatus(void);
extern void ClanPub_CopySnapshot(u8 *);
extern void ClanPub_DestroyIfClosed(void);
extern s32 MenuGraphics_FinishSubDisplayShutdownAndStartSceneTask(void);
extern s32 UiResource_AreLoadsComplete(void);
extern void UiTextPanel_AcquireGroup(void);
extern void *Mem_AllocFromHeap(s32, s32, s32, s32);
extern void MI_CpuCopy8(const u8 *, void *, s32);

const ResourceLoadDescriptor gMenuWidgetTimedEntryFlowLoadDescriptors[20] = {
    { 1, 255, { 0, 0 }, (u32)gMenuWidgetTimedEntryFlowLayoutLoadKeyStorage },
    { 3, 6, { 0, 0 }, 0x2d },
    { 3, 6, { 0, 0 }, 0x6 },
    { 3, 6, { 0, 0 }, 0x8 },
    { 3, 6, { 0, 0 }, 0xa },
    { 3, 6, { 0, 0 }, 0xb },
    { 3, 6, { 0, 0 }, 0x4 },
    { 4, 6, { 0, 0 }, 0xb },
    { 4, 6, { 0, 0 }, 0xd },
    { 4, 6, { 0, 0 }, 0xe },
    { 4, 6, { 0, 0 }, 0xc },
    { 4, 6, { 0, 0 }, 0x8 },
    { 6, 5, { 0, 0 }, 0x0 },
    { 6, 5, { 0, 0 }, 0x1 },
    { 6, 5, { 0, 0 }, 0x2 },
    { 10, 4, { 0, 0 }, 0x0 },
    { 10, 4, { 0, 0 }, 0x10000 },
    { 10, 4, { 0, 0 }, 0x20000 },
    { 10, 5, { 0, 0 }, 0x1 },
    { 9, 255, { 0, 0 }, 0x8 },
};

u32 gMenuWidgetHostListOverlaySlotId = 7;

void MenuWidget_EnsureDefaultNumericWindow(MenuWidgetTimedEntryFlowWindow *flowWindow)
{
    s32 displayType = 2;
    if (UiWindow_IsDefaultNumericWindowPresent(flowWindow) != 0) return;
    if (flowWindow->flowState != 3 && flowWindow->flowState != 4 && flowWindow->flowState != 5) goto go;
    goto end;
go:
    if (gMenuWidgetTimedEntryFlowState.data->choiceType == 3) displayType = 4;
end:
    UiWindow_GetOrCreateNumericWindowWithDefaults(displayType);
    UiWindow_SetDefaultNumericWindowDrawPriority(0x5a);
}

#pragma opt_strength_reduction off
void MenuWidget_InitializeHostChoiceSelection(MenuWidgetTimedEntryFlowWindow *flowWindow)
{
    s32 i;
    MenuWidget_BuildPackedChoiceAvailabilityList(&flowWindow->packedChoices);
    if (gMenuWidgetTimedEntryFlowState.data->choiceType != 6) return;
    gMenuWidgetTimedEntryFlowState.data->choiceType = 4;
    i = 0;
    goto cond;
body:
    if (flowWindow->packedChoices.choices[i].choiceEnabled) {
        gMenuWidgetTimedEntryFlowState.data->choiceType = flowWindow->packedChoices.choices[i].choiceType;
        return;
    }
    i++;
cond:
    if (i < *(volatile u8 *)&flowWindow->packedChoices.choiceCount) goto body;
}
#pragma opt_strength_reduction reset

s32 MenuWidget_CanStepHostListSelection(void *o)
{
    MenuWidgetTimedEntryFlowData *flowData;
    if (o == 0) return 0;
    flowData = gMenuWidgetTimedEntryFlowState.data;
    if (flowData->listSelection.recordCount == 0) return 0;
    switch (flowData->contentSelector) {
    case 0:
    case 7:
        return 0;
    }
    if (flowData->choiceType == 3) {
        if (MenuWidget_IsPackedChoiceAvailableWithoutEntryReference(3) == 0) return 0;
    }
    flowData = gMenuWidgetTimedEntryFlowState.data;
    if (flowData->listSelection.records[flowData->listSelection.selectedRecordIndex].valueCount < 2) return 0;
    return 1;
}

s32 MenuWidget_EnterTimedEntryFlowState(MenuWidgetTimedEntryFlowWindow *flowWindow, u32 nextState)
{
    TimedMessageHostOptions initialMessageOptions;
    TimedMessageHostOptions choiceMessageOptions;
    CompositeMenuInputOptions compositeOptions;
    MenuWidgetTimedEntryFlowData *flowData;
    s32 storedStateByte;
    if (flowWindow == 0) return 0;
    if (flowWindow->flowState == nextState) return 1;
    switch (nextState) {
    case 2:
        MI_CpuFill8(&initialMessageOptions, 0, 8);
        initialMessageOptions.fl1 = 1;
        flowWindow->timedMessageHost = MenuWidget_CreateTimedMessageHost(0, &initialMessageOptions);
        MenuWidget_InitializeHostChoiceSelection(flowWindow);
        break;
    case 19: {
        u32 messageId;
        switch (flowWindow->messageResumeMode) {
        case 1:
            messageId = (u32)abs_0000b00a;
            break;
        case 2:
            MenuWidget_SetNestedListHitTestEnabled(flowWindow->listSelectionHost, 0);
            messageId = (u32)abs_0000b05f;
            break;
        }
        flowWindow->messageRequestHost = MenuWidget_CreateMessageRequestHost(messageId);
        break;
    }
    case 3:
        flowWindow->packedChoiceHost = MenuWidget_CreatePackedChoiceHost(gMenuWidgetTimedEntryFlowState.data->choiceType, &flowWindow->packedChoices, flowWindow->timedMessageHost);
        break;
    case 4: {
        s32 choiceMessageId;
        MenuWidget_InitializeHostChoiceSelection(flowWindow);
        choiceMessageId = MenuWidget_GetPackedChoiceCodeByType(&flowWindow->packedChoices, gMenuWidgetTimedEntryFlowState.data->choiceType);
        MI_CpuFill8(&choiceMessageOptions, 0, 8);
        choiceMessageOptions.fl0 = 1;
        choiceMessageOptions.fl1 = 1;
        choiceMessageOptions.messageIdOverride = choiceMessageId;
        flowWindow->timedMessageHost = MenuWidget_CreateTimedMessageHost(2, &choiceMessageOptions);
        break;
    }
    case 5:
        flowWindow->packedChoiceHost = MenuWidget_CreatePackedChoiceHost(gMenuWidgetTimedEntryFlowState.data->choiceType, &flowWindow->packedChoices, flowWindow->timedMessageHost);
        break;
    case 7:
        MenuWidget_RequestMessageHostClose(flowWindow->packedChoiceHost);
        MenuWidget_RequestMessageHostClose(flowWindow->timedMessageHost);
        break;
    case 8:
        if (flowWindow->listSelectionHost != 0) MenuWidget_Dismiss(flowWindow->listSelectionHost);
        flowWindow->listSelectionHost = MenuWidget_CreateListSelectionHost(gMenuWidgetTimedEntryFlowState.data->resolvedChoiceType, &gMenuWidgetTimedEntryFlowState.data->listSelection, (u32)gMenuWidgetTimedEntryFlowState.data->listSelectionSnapshot);
        break;
    case 10:
        MenuWidget_CloseTree(flowWindow->listSelectionHost);
        break;
    case 11:
        if (flowWindow->compositeMenu != 0) MenuWidget_Dismiss(flowWindow->compositeMenu);
        MI_CpuFill8(&compositeOptions, 0, 4);
        flowWindow->flags.listSelectionSteppingEnabled = MenuWidget_CanStepHostListSelection(flowWindow);
        flowData = gMenuWidgetTimedEntryFlowState.data;
        compositeOptions.listSelectionSteppingEnabled = flowWindow->flags.listSelectionSteppingEnabled;
        flowWindow->compositeMenu = MenuWidget_CreateCompositeMenu(flowData->contentSelector, flowData->selectedValue, &compositeOptions, flowData->compositePageSelection);
        break;
    case 13:
        MenuWidget_CloseTree(flowWindow->compositeMenu);
        break;
    case 14: {
        s32 useRequirementMessageSelection;
        u32 timedMessagePreset;
        useRequirementMessageSelection = 1;
        flowWindow->entryDeficitCode = MenuWidget_BuildEntryGroupDisplayData(gMenuWidgetTimedEntryFlowState.data->selectedValue, &flowWindow->entryRequirements, 0);
        if (gMenuWidgetTimedEntryFlowState.data->contentResultCode == 4) useRequirementMessageSelection = 0;
        if (useRequirementMessageSelection != 0 && flowWindow->entryDeficitCode != 0) MenuWidget_BuildEntryGroupDisplayData(gMenuWidgetTimedEntryFlowState.data->selectedValue, &flowWindow->entryRequirements, 1);
        Text_SetEntryDetailSubstitutions(&flowWindow->entryRequirements);
        if (useRequirementMessageSelection != 0) {
            switch (flowWindow->entryDeficitCode) {
            case 0:
                if (flowWindow->entryRequirements.requiredAmount == 0) {
                    timedMessagePreset = 3;
                } else {
                    timedMessagePreset = gMenuWidgetTimedEntryRequirementMessagePresetStorage[flowWindow->entryRequirements.usesChargeAmount][flowWindow->entryRequirements.itemRequirementCount];
                }
                break;
            case 1:
                if (flowWindow->entryRequirements.usesChargeAmount == 1) timedMessagePreset = 0x11; else timedMessagePreset = 0xa;
                break;
            case 2:
                timedMessagePreset = 0xb;
                break;
            case 3:
                timedMessagePreset = 0xc;
                break;
            case 4:
            case 5:
            case 6:
            case 7:
                timedMessagePreset = (u8)(flowWindow->entryRequirements.valueRequirementCount + 0xc);
                break;
            }
            if (flowWindow->entryDeficitCode == 0) flowWindow->requirementMessageMode = 0; else flowWindow->requirementMessageMode = 1;
        } else {
            flowWindow->requirementMessageMode = 2;
            timedMessagePreset = 0x12;
        }
        flowWindow->timedMessageHost = MenuWidget_CreateTimedMessageHost(timedMessagePreset, 0);
        break;
    }
    case 18:
        MenuWidget_RequestMessageHostClose(flowWindow->timedMessageHost);
        break;
    case 21:
        MenuWidget_RequestMessageHostClose(flowWindow->packedChoiceHost);
        UiWindow_RequestDefaultNumericWindowClose();
        MenuWidget_SetTimedMessageHostMessageId(flowWindow->timedMessageHost, (u32)abs_0000aff1);
        MenuWidget_SetTimedMessageHostPreset(flowWindow->timedMessageHost, 1);
        break;
    case 22:
        MenuWidget_RequestMessageHostClose(flowWindow->timedMessageHost);
        Sound_PlayMenuEffect(5);
        break;
    case 24:
        Graphics_RequestScreenFade(1, 3, 0x10, 0);
        flowWindow->flags.screenFadeWaitPending = 0;
        break;
    case 26:
        break;
    }
    flowWindow->flowState = nextState;
    storedStateByte = nextState & 0xff;
    switch (storedStateByte) {
    case 3:
    case 4:
    case 5:
    case 14:
        MenuWidget_EnsureDefaultNumericWindow(flowWindow);
        break;
    }
    return 1;
}

static inline s32 IsFlag39Set(void) { return SaveData_GetFlag(0x39) != 0; }
s32 MenuWidget_AdvanceTimedMessageAndApplyActions(MenuWidgetTimedEntryFlowWindow *timedMessageWindow)
{
    u32 r = 0;
    MenuWidgetTimedEntryFlowData *flowData;
    if (MenuWidget_AdvanceTimedMessageHostPage(timedMessageWindow->timedMessageHost) == 0) return r;
    flowData = gMenuWidgetTimedEntryFlowState.data;
    switch (flowData->contentResultCode) {
    case 3:
        if (timedMessageWindow->entryDeficitCode == 0) MenuWidget_StartEntryGroupDayCountdownThunk(flowData->selectedValue, r);
        r = 1;
        break;
    case 4:
        MenuWidget_ClearEntryGroupMappingsAndResetCountdownThunk(flowData->selectedValue);
        r = 1;
        break;
    }
    if (IsFlag39Set()) {
        if (gMenuWidgetTimedEntryFlowState.data->choiceType == 1) {
            if (MenuWidget_IsPackedChoiceAvailableWithoutEntryReference(gMenuWidgetTimedEntryFlowState.data->choiceType) == 0) {
                timedMessageWindow->flags.exitRequested = 1;
                r = 1;
            }
        }
    }
    if (r != 0) UiWindow_RequestDefaultNumericWindowClose();
    return 1;
}

s32 MenuWidget_StepHostListSelection(MenuWidgetTimedEntryFlowWindow *hostListWindow)
{
    u16 pressedButtons;
    u16 repeatButtons;
    s32 visibleRowCount;
    MenuWidgetListSelectionRecord *listRecord;
    u32 selectedIndex;
    u32 choiceType;
    u32 selectedValue;
    pressedButtons = Pad_GetPressed();
    repeatButtons = Pad_GetRepeat();
    if (!hostListWindow->flags.listSelectionSteppingEnabled) return -1;
    listRecord = &gMenuWidgetTimedEntryFlowState.data->listSelection.records[gMenuWidgetTimedEntryFlowState.data->listSelection.selectedRecordIndex];
    visibleRowCount = MenuWidget_GetListPresetVisibleRowCount(gMenuWidgetTimedEntryFlowState.data->resolvedChoiceType);
    MenuWidget_MapTouchHitToPadInput(hostListWindow->compositeMenu, &pressedButtons, &repeatButtons, 0x100);
    if (repeatButtons & 0x200) {
        if (listRecord->selectedIndex == 0) {
            if (pressedButtons & 0x200) {
                listRecord->selectedIndex = listRecord->valueCount - 1;
                listRecord->firstVisibleIndex = listRecord->valueCount - visibleRowCount;
            } else {
                return -1;
            }
        } else {
            listRecord->selectedIndex = listRecord->selectedIndex - 1;
            if (listRecord->selectedIndex < listRecord->firstVisibleIndex) listRecord->firstVisibleIndex = listRecord->selectedIndex;
        }
    } else if (repeatButtons & 0x100) {
        if (listRecord->selectedIndex == listRecord->valueCount - 1) {
            if (pressedButtons & 0x100) {
                listRecord->selectedIndex = 0;
                listRecord->firstVisibleIndex = 0;
            } else {
                return -1;
            }
        } else {
            listRecord->selectedIndex = listRecord->selectedIndex + 1;
            if (listRecord->selectedIndex >= listRecord->firstVisibleIndex + visibleRowCount) listRecord->firstVisibleIndex = listRecord->selectedIndex - (visibleRowCount - 1);
        }
    } else {
        return -1;
    }
    selectedIndex = listRecord->selectedIndex;
    choiceType = gMenuWidgetTimedEntryFlowState.data->resolvedChoiceType;
    switch (choiceType) {
    case 0:
    case 4:
    case 5:
        selectedValue = ((u8 *)listRecord->values)[selectedIndex];
        break;
    default:
        selectedValue = ((u16 *)listRecord->values)[selectedIndex];
        break;
    }
    listRecord->selectionRowOffset = selectedIndex - listRecord->firstVisibleIndex;
    return (s16)selectedValue;
}

typedef struct { u16 h0, timedMessageResult, compositePageSelectionBytes, h6; MenuWidgetFlowResultView compositeContentResult, listContentResult, packedChoiceResult; TimedFlowMessageRequestParametersView messageRequestParameters; } TimedEntryFlowWorkspace;

s32 MenuWidget_ProcessTimedEntryFlowState(MenuWidgetTimedEntryFlowWindow *flowWindow)
{
    TimedEntryFlowWorkspace flowWorkspace;
    switch (flowWindow->flowState) {
    case 0:
    case 1:
        break;
    case 2: {
        if (MenuWidget_ReadTimedMessageHostResult(flowWindow->timedMessageHost, &flowWorkspace.h6) == 0) break;
        if (SaveData_GetFlag(0x7a4) == 0 && MenuWidget_IsPackedChoiceAvailableWithoutEntryReference(3) != 0) {
            gMenuWidgetTimedEntryFlowState.data->choiceType = 3;
            SaveData_SetFlag(0x7a4, 1);
            flowWindow->messageResumeMode = 1;
            return 0x13;
        }
        return 3;
    }
    case 19:
        return 0x14;
    case 20:
        flowWindow->messageRequestHost = MenuWidget_DestroyIfClosed(flowWindow->messageRequestHost);
        if (flowWindow->messageRequestHost != 0) break;
        switch (flowWindow->messageResumeMode) {
        case 1:
            return 3;
        case 2:
            MenuWidget_SetNestedListHitTestEnabled(flowWindow->listSelectionHost, 1);
            MenuWidget_SetInteractionEnabled(flowWindow->listSelectionHost, 1);
            return 9;
        }
        break;
    case 3:
        return 6;
    case 4:
        if (MenuWidget_IsTimedMessageHostOpen(flowWindow->timedMessageHost) == 0) break;
        return 5;
    case 5:
        return 6;
    case 6: {
        if (MenuWidget_TryReadPackedChoiceHostResult(flowWindow->packedChoiceHost, &flowWorkspace.packedChoiceResult) == 0) break;
        gMenuWidgetTimedEntryFlowState.data->choiceType = flowWorkspace.packedChoiceResult.resultDetailCode;
        gMenuWidgetTimedEntryFlowState.data->resolvedChoiceType = MenuWidget_FindPackedChoiceType(&flowWindow->packedChoices, gMenuWidgetTimedEntryFlowState.data->choiceType);
        switch (flowWorkspace.packedChoiceResult.resultCode) {
        case 1:
            gMenuWidgetTimedEntryFlowState.data->selectedValue = flowWorkspace.packedChoiceResult.selectedValue;
            if (gMenuWidgetTimedEntryFlowState.data->selectedValue != 0xffff) {
                switch (gMenuWidgetTimedEntryFlowState.data->resolvedChoiceType) {
                case 0:
                    gMenuWidgetTimedEntryFlowState.data->contentSelector = 0;
                    break;
                case 1:
                case 2:
                case 3:
                    gMenuWidgetTimedEntryFlowState.data->contentSelector = 4;
                    break;
                case 4:
                    gMenuWidgetTimedEntryFlowState.data->contentSelector = 7;
                    break;
                }
            }
            UiWindow_RequestDefaultNumericWindowClose();
            return 7;
        case 2:
            gMenuWidgetTimedEntryFlowState.data->choiceType = 6;
            return 0x15;
        }
        break;
    }
    case 7:
        flowWindow->packedChoiceHost = MenuWidget_DestroyTimedMessageHostIfClosed(flowWindow->packedChoiceHost);
        flowWindow->timedMessageHost = MenuWidget_DestroyTimedMessageHostIfClosed(flowWindow->timedMessageHost);
        if (flowWindow->packedChoiceHost == 0 && flowWindow->timedMessageHost == 0) {
            return gMenuWidgetTimedEntryFlowState.data->selectedValue != 0xffff ? 0xb : 8;
        }
        break;
    case 8:
        return 9;
    case 9: {
        if (gMenuWidgetTimedEntryFlowState.data->choiceType == 3 && SaveData_GetFlag(0x4b) == 0 && MenuWidget_IsReady(flowWindow->listSelectionHost) != 0) {
            MenuWidget_SetInteractionEnabled(flowWindow->listSelectionHost, 0);
            SaveData_SetFlag(0x4b, 1);
            flowWindow->messageResumeMode = 2;
            return 0x13;
        }
        if (MenuWidget_TryReadContentSelectionResult(flowWindow->listSelectionHost, &flowWorkspace.listContentResult) == 0) break;
        gMenuWidgetTimedEntryFlowState.data->contentResultCode = flowWorkspace.listContentResult.resultCode;
        gMenuWidgetTimedEntryFlowState.data->contentSelector = flowWorkspace.listContentResult.resultDetailCode;
        gMenuWidgetTimedEntryFlowState.data->selectedValue = flowWorkspace.listContentResult.selectedValue;
        MenuWidget_CopyListSelectionSnapshot(flowWindow->listSelectionHost, &gMenuWidgetTimedEntryFlowState.data->listSelectionSnapshotStorage);
        if (gMenuWidgetTimedEntryFlowState.data->contentResultCode == 1) {
            gMenuWidgetTimedEntryFlowState.data->listSelectionSnapshot = &gMenuWidgetTimedEntryFlowState.data->listSelectionSnapshotStorage;
        } else {
            gMenuWidgetTimedEntryFlowState.data->listSelectionSnapshot = 0;
            if (gMenuWidgetTimedEntryFlowState.data->choiceType == 3) UiWindow_RequestDefaultNumericWindowClose();
        }
        return 0xa;
    }
    case 10:
        flowWindow->listSelectionHost = MenuWidget_DestroyIfClosed(flowWindow->listSelectionHost);
        if (flowWindow->listSelectionHost != 0) break;
        switch (gMenuWidgetTimedEntryFlowState.data->contentResultCode) {
        case 1:
            return 0xb;
        case 2:
            return 4;
        }
        break;
    case 11:
        return 0xc;
    case 12:
        if (flowWindow->flags.compositeRefreshPending != 0) {
            if (MenuWidget_IsCompositeContentRefreshIdle(flowWindow->compositeMenu) == 0) break;
            MenuWidget_SetCompositeInputEnabled(flowWindow->compositeMenu, 1);
            flowWindow->flags.compositeRefreshPending = 0;
            break;
        } else {
            u32 closeNumericWindowRequested;
            if (MenuWidget_TryReadContentSelectionResult(flowWindow->compositeMenu, &flowWorkspace.compositeContentResult) != 0) {
                gMenuWidgetTimedEntryFlowState.data->contentResultCode = flowWorkspace.compositeContentResult.resultCode;
                closeNumericWindowRequested = 0;
                gMenuWidgetTimedEntryFlowState.data->contentSelector = flowWorkspace.compositeContentResult.resultDetailCode;
                gMenuWidgetTimedEntryFlowState.data->selectedValue = flowWorkspace.compositeContentResult.selectedValue;
                MenuWidget_TryCopyCompositePageSelection(flowWindow->compositeMenu, &gMenuWidgetTimedEntryFlowState.data->compositePageSelectionStorage);
                if (gMenuWidgetTimedEntryFlowState.data->contentResultCode == 5) {
                    gMenuWidgetTimedEntryFlowState.data->compositePageSelection = (u32)&gMenuWidgetTimedEntryFlowState.data->compositePageSelectionStorage;
                    closeNumericWindowRequested = 1;
                } else {
                    gMenuWidgetTimedEntryFlowState.data->compositePageSelection = closeNumericWindowRequested;
                    if (gMenuWidgetTimedEntryFlowState.data->contentResultCode != 4 && gMenuWidgetTimedEntryFlowState.data->choiceType == 3) {
                        if (MenuWidget_IsPackedChoiceAvailableWithoutEntryReference(3) == 0) closeNumericWindowRequested = 1;
                    }
                }
                if (closeNumericWindowRequested != 0) UiWindow_RequestDefaultNumericWindowClose();
                return 0xd;
            } else {
                s32 nextSelectionValue;
                if (MenuWidget_CanChangeCompositeEntry(flowWindow->compositeMenu) == 0) break;
                nextSelectionValue = MenuWidget_StepHostListSelection(flowWindow);
                if (nextSelectionValue == -1) break;
                MenuWidget_TryCopyCompositePageSelection(flowWindow->compositeMenu, &flowWorkspace.compositePageSelectionBytes);
                MenuWidget_SetCompositeInputEnabled(flowWindow->compositeMenu, 0);
                nextSelectionValue = (u16)nextSelectionValue;
                MenuWidget_ReconfigureCompositeMenu(flowWindow->compositeMenu, gMenuWidgetTimedEntryFlowState.data->contentSelector, nextSelectionValue, &flowWorkspace.compositePageSelectionBytes);
                flowWindow->flags.compositeRefreshPending = 1;
                {
                    MenuWidgetListSelectionSnapshot *listSnapshot = gMenuWidgetTimedEntryFlowState.data->listSelectionSnapshot;
                    if (listSnapshot != 0) {
                        MenuWidgetListSelectionRecord *currentListRecord = &gMenuWidgetTimedEntryFlowState.data->listSelection.records[gMenuWidgetTimedEntryFlowState.data->listSelection.selectedRecordIndex];
                        MenuWidgetListSelectionSnapshotRow *snapshotRow = &listSnapshot->rows[listSnapshot->selectedRecordIndex];
                        snapshotRow->firstVisibleIndex = currentListRecord->firstVisibleIndex;
                        snapshotRow->selectedValue = nextSelectionValue;
                        snapshotRow->selectionRowOffset = currentListRecord->selectionRowOffset;
                    }
                }
                Sound_PlayMenuEffect(8);
                break;
            }
        }
    case 13:
        flowWindow->compositeMenu = MenuWidget_DestroyIfClosed(flowWindow->compositeMenu);
        if (flowWindow->compositeMenu != 0) break;
        switch (gMenuWidgetTimedEntryFlowState.data->contentResultCode) {
        case 1:
        case 3:
        case 4:
            return 0xe;
        case 5:
            flowWindow->exitStatus = 1;
            return 0x18;
        case 2:
            if (MenuWidget_IsPackedChoiceAvailableWithoutEntryReference(gMenuWidgetTimedEntryFlowState.data->choiceType) != 0) return 8;
            gMenuWidgetTimedEntryFlowState.data->listSelectionSnapshot = 0;
            return 4;
        }
        break;
    case 14:
        flowWindow->messageActionCode = 0xc;
        flowWindow->flags.requiredAmountApplied = 0;
        flowWindow->flags.itemRequirementsApplied = 0;
        return 0xf;
    case 15: {
        u32 messageActionCode;
        if (MenuWidget_ReadTimedMessageHostResult(flowWindow->timedMessageHost, &flowWorkspace.timedMessageResult) == 0) break;
        messageActionCode = ((MenuWidgetFlowResultView *)&flowWorkspace.timedMessageResult)->resultDetailCode;
        switch (messageActionCode) {
        case 4:
            if (flowWindow->flags.requiredAmountApplied == 0) {
                UiWindow_AdjustDefaultAnimatedNumber(-flowWindow->entryRequirements.requiredAmount);
                flowWindow->flags.requiredAmountApplied = 1;
            }
            break;
        case 5:
            if (flowWindow->flags.itemRequirementsApplied == 0) {
                s32 removalItemIndex;
                removalItemIndex = 0;
                goto c5;
            b5:
                Inventory_AdjustQuantity(flowWindow->entryRequirements.itemRequirements[removalItemIndex].itemId, (s8)-flowWindow->entryRequirements.itemRequirements[removalItemIndex].requiredCount);
                removalItemIndex++;
            c5:
                if (removalItemIndex < flowWindow->entryRequirements.itemRequirementCount) goto b5;
                flowWindow->flags.itemRequirementsApplied = 1;
            }
            break;
        case 10:
            if (flowWindow->flags.itemRequirementsApplied == 0) {
                s32 additionItemIndex;
                additionItemIndex = 0;
                goto c10;
            b10:
                Inventory_AdjustQuantity(flowWindow->entryRequirements.itemRequirements[additionItemIndex].itemId, (s8)flowWindow->entryRequirements.itemRequirements[additionItemIndex].requiredCount);
                additionItemIndex++;
            c10:
                if (additionItemIndex < flowWindow->entryRequirements.itemRequirementCount) goto b10;
                flowWindow->flags.itemRequirementsApplied = 1;
            }
            break;
        }
        messageActionCode = ((MenuWidgetFlowResultView *)&flowWorkspace.timedMessageResult)->resultDetailCode;
        flowWindow->messageActionCode = messageActionCode;
        if (messageActionCode == 4) {
            flowWindow->waitCountdown = 0x1e;
            return 0x10;
        }
        if (MenuWidget_AdvanceTimedMessageAndApplyActions(flowWindow) == 0) break;
        return 0x12;
    }
    case 16:
        if (flowWindow->messageActionCode == 4) {
            if (UiWindow_IsDefaultNumberAnimationComplete() == 0) break;
        }
        if (flowWindow->messageActionCode == 5) {
            if (UiWindow_IsRequestComplete(flowWindow->messageRequest) == 0) break;
            UiWindow_DestroyRequest(flowWindow->messageRequest);
            flowWindow->messageRequest = 0;
        }
        if (flowWindow->waitCountdown != 0) {
            flowWindow->waitCountdown--;
            break;
        }
        if (MenuWidget_AdvanceTimedMessageAndApplyActions(flowWindow) != 0) return 0x12;
        return 0xf;
    case 17:
        if (flowWindow->messageActionCode == 5) {
            if (UiWindow_IsRequestComplete(flowWindow->messageRequest) == 0) break;
            UiWindow_DestroyRequest(flowWindow->messageRequest);
            flowWindow->messageRequest = 0;
        }
        if (gMenuWidgetTimedEntryFlowState.data->choiceType == 3) {
            if (flowWindow->requirementMessageMode != 1) return 4;
        }
        if (MenuWidget_IsPackedChoiceAvailableWithoutEntryReference(gMenuWidgetTimedEntryFlowState.data->choiceType) == 0) {
            if (flowWindow->flags.exitRequested != 0) return 0x17;
            gMenuWidgetTimedEntryFlowState.data->listSelectionSnapshot = 0;
            return 4;
        }
        return 8;
    case 18:
        flowWindow->timedMessageHost = MenuWidget_DestroyTimedMessageHostIfClosed(flowWindow->timedMessageHost);
        if (flowWindow->timedMessageHost != 0) break;
        if (flowWindow->messageActionCode == 5) {
            MI_CpuFill8(&flowWorkspace.messageRequestParameters, 0, 0x34);
            flowWorkspace.messageRequestParameters.callbackHostAddress = (u32)flowWindow;
            flowWorkspace.messageRequestParameters.messageId = 0xafee;
            if (flowWindow->entryRequirements.itemRequirementCount >= 2) flowWorkspace.messageRequestParameters.messageId = 0xafef;
            flowWorkspace.messageRequestParameters.advanceButtonMask = 3;
            MI_CpuFill8(&flowWorkspace.messageRequestParameters, 0, 0x24);
            {
            u32 messageWindowFlags;
            flowWorkspace.messageRequestParameters.sizeMode = 1;
            messageWindowFlags = *(u32 *)&flowWorkspace.messageRequestParameters.creationControlBits; messageWindowFlags |= 8; messageWindowFlags &= ~1; messageWindowFlags |= 1;
            flowWorkspace.messageRequestParameters.frameStyle = 0;
            flowWorkspace.messageRequestParameters.titleSelector = 0;
            flowWorkspace.messageRequestParameters.revealDelayMode = 1;
            flowWorkspace.messageRequestParameters.xPlacementOperand = 0x7fff;
            flowWorkspace.messageRequestParameters.yPlacementOperand = 0x7fff;
            flowWorkspace.messageRequestParameters.verticalAnchorMode = 0;
            flowWorkspace.messageRequestParameters.transitionMode = 1;
            flowWorkspace.messageRequestParameters.sizeMode = 1;
            *(u32 *)&flowWorkspace.messageRequestParameters.creationControlBits = messageWindowFlags;
            }
            flowWindow->messageRequest = UiWindow_CreateMessageRequest((u32)&flowWorkspace.messageRequestParameters);
            UiWindow_OpenRequest((struct UiRequestOpenStatePrefixView *)flowWindow->messageRequest);
            return 0x11;
        }
        if (gMenuWidgetTimedEntryFlowState.data->choiceType == 3) {
            if (flowWindow->requirementMessageMode != 1) return 4;
        }
        if (MenuWidget_IsPackedChoiceAvailableWithoutEntryReference(gMenuWidgetTimedEntryFlowState.data->choiceType) == 0) {
            if (flowWindow->flags.exitRequested != 0) return 0x17;
            gMenuWidgetTimedEntryFlowState.data->listSelectionSnapshot = 0;
            return 4;
        }
        return 8;
    case 21: {
        flowWindow->packedChoiceHost = MenuWidget_DestroyTimedMessageHostIfClosed(flowWindow->packedChoiceHost);
        if (flowWindow->packedChoiceHost != 0) break;
        if (UiWindow_GetDefaultNumericWindowState() != 6) break;
        if (MenuWidget_ReadTimedMessageHostResult(flowWindow->timedMessageHost, &flowWorkspace.h0) == 0) break;
        return 0x16;
    }
    case 22:
        flowWindow->timedMessageHost = MenuWidget_DestroyTimedMessageHostIfClosed(flowWindow->timedMessageHost);
        if (flowWindow->timedMessageHost != 0) break;
        return 0x19;
    case 23:
    case 24:
        if (flowWindow->flags.screenFadeWaitPending != 0) {
            if (Graphics_IsLastRequestedScreenFadeComplete() == 0) break;
            flowWindow->flags.screenFadeWaitPending = 0;
        }
        if (UiWindow_GetDefaultNumericWindowState() == 6) return 0x19;
        break;
    }
    return 0;
}

static inline BOOL IsFlag39SetForHandler(void) { return SaveData_GetFlag(0x39) != 0; }
s32 MenuWidget_HandleTimedEntryFlowMessage(MenuWidgetTimedEntryFlowWindow *self, u32 *msg)
{
    s32 nextState;
    s32 t;
    switch (*msg) {
    case 1:
        ResourceHeap_Shutdown();
        ResourceHeap_InitCompactLayout();
        self->exitStatus = 0;
        self->messageResumeMode = 0;
        self->flagsWord = 0;
        self->timedMessageHost = 0;
        self->packedChoiceHost = 0;
        self->listSelectionHost = 0;
        self->compositeMenu = 0;
        self->messageRequestHost = 0;
        self->messageRequest = 0;
        self->resourceLoadGroup = ResourceLoad_Start((u32)gMenuWidgetTimedEntryFlowLoadDescriptors, 0x14, (u32)self);
        self->flowState = 1;
        UiObj_SetRect(self, 0, 0, 0x100, 0xc0);
        MenuWidget_SetResourceSource(0);
        MenuWidget_SetVariantSelector(0);
        MenuWidget_SetEntryFlowMode(1);
        gMenuWidgetTimedEntryFlowState.window = self;
        break;
    case 7:
        if (gMenuWidgetTimedEntryFlowState.data->selectedValue == 0) MenuWidget_RefreshAllEntryConditionStates();
        UiObj_ShowTree(self);
        break;
    case 5:
        nextState = 2;
        if (IsFlag39SetForHandler()) {
            nextState = 4;
        } else if (gMenuWidgetTimedEntryFlowState.data->selectedValue != 0) {
            if (MenuWidget_GroupHasEntryInStatesSevenEightOrTwelve(gMenuWidgetTimedEntryFlowState.data->selectedValue) != 0) {
                MenuWidgetTimedEntryFlowData *flowData = gMenuWidgetTimedEntryFlowState.data;
                t = flowData->contentSelector;
                if (t != 1 && t != 2) {
                    if (t == 4) nextState = 8;
                } else {
                    nextState = 0xe;
                }
                flowData->compositePageSelection = 0;
            } else {
                nextState = 0xb;
            }
        }
        if (nextState != 2) MenuWidget_InitializeHostChoiceSelection(self);
        MenuWidget_EnterTimedEntryFlowState(self, nextState);
        break;
    case 8:
        t = MenuWidget_ProcessTimedEntryFlowState(self);
        if (t != 0) MenuWidget_EnterTimedEntryFlowState(self, t);
        break;
    case 2:
        if (self->timedMessageHost != 0) {
            if (self->timedMessageHost != 0) UiObj_Destroy(self->timedMessageHost);
            self->timedMessageHost = 0;
        }
        if (self->packedChoiceHost != 0) {
            if (self->packedChoiceHost != 0) UiObj_Destroy(self->packedChoiceHost);
            self->packedChoiceHost = 0;
        }
        if (self->listSelectionHost != 0) {
            MenuWidget_Dismiss(self->listSelectionHost);
            self->listSelectionHost = 0;
        }
        if (self->compositeMenu != 0) {
            MenuWidget_Dismiss(self->compositeMenu);
            self->compositeMenu = 0;
        }
        ResourceLoad_RequestDestroy(self->resourceLoadGroup);
        gMenuWidgetTimedEntryFlowState.window = 0;
        ResourceHeap_Shutdown();
        ResourceHeap_InitDefaultLayout();
        break;
    default:
        return Stub_ReturnZero(self, 0);
    }
    return 0;
}

void MenuWidget_CreateTimedEntryFlowIfAbsent(void)
{
    if (gMenuWidgetTimedEntryFlowState.window != 0) return;
    UiObj_Create(0, sizeof(MenuWidgetTimedEntryFlowWindow), (void *)MenuWidget_HandleTimedEntryFlowMessage, 0);
}

u32 MenuWidget_GetTimedEntryFlowStatus(void)
{
    MenuWidgetTimedEntryFlowWindow *flowWindow = gMenuWidgetTimedEntryFlowState.window;
    if (flowWindow == 0) return 0;
    if (flowWindow->flowState != MENU_WIDGET_TIMED_ENTRY_FLOW_STATE_DONE) return 3;
    return flowWindow->exitStatus;
}

void MenuWidget_RequestTimedEntryFlowDestroy(void)
{
    if (gMenuWidgetTimedEntryFlowState.window == 0) return;
    UiObj_RequestDestroy(gMenuWidgetTimedEntryFlowState.window);
}

s32 MenuWidget_GetTimedEntryFlowLayoutResource(void)
{
    if (gMenuWidgetTimedEntryFlowState.window == 0) return 0;
    return ResourceLoad_GetFilePayloadByKey(gMenuWidgetTimedEntryFlowState.window->resourceLoadGroup, gMenuWidgetTimedEntryFlowLayoutKeyStorage);
}

u32 MenuWidget_GetHostListView(u32 choiceKey)
{
    s32 choiceType;
    if (gMenuWidgetTimedEntryFlowState.window == 0) return 0;
    if (choiceKey >= 6) return 0;
    choiceType = MenuWidget_FindPackedChoiceTypeByKey(&gMenuWidgetTimedEntryFlowState.window->packedChoices, choiceKey);
    if (choiceType == 5) return 0;
    return gMenuWidgetTimedEntryFlowState.data->hostListViews[choiceType];
}

void MenuWidget_SetHostListViewByChoiceKey(u32 presetIndex, u32 viewId)
{
    s32 choiceType;
    if (gMenuWidgetTimedEntryFlowState.window == 0) return;
    if (presetIndex >= 6 || viewId >= 7) return;
    choiceType = MenuWidget_FindPackedChoiceTypeByKey(&gMenuWidgetTimedEntryFlowState.window->packedChoices, presetIndex);
    if (choiceType == 5) return;
    gMenuWidgetTimedEntryFlowState.data->hostListViews[choiceType] = viewId;
}

void MenuWidget_RunHostListOverlayTask(u32 *self)
{
    s32 scriptMode;
    s32 flowStatus;
    u32 messageId;
    switch (self[2]) {
    case 0:
        if (EventScript_GetOverlayLoadHandshakeState() != 1) return;
        Overlay_LoadSlot(gMenuWidgetHostListOverlaySlotId);
        gUiWindowSharedHelpLayoutResource = UiLayout_Load(gMenuWidgetHostListHelpLayoutKeyStorage, 2);
        if (MsgGroup_GetLoadState(0x11) == 0) Msg_LoadGroup(6, 0x11, 1);
        self[2] = 1;
    case 1:
        if (MsgGroup_GetLoadState(0x11) != 2) return;
        if (UiResource_AreLoadsComplete() == 0) return;
        UiTextPanel_AcquireGroup();
        UiTextPanel_SetGroupOffset(2, 0, 0xad);
        if (gMenuWidgetTimedEntryFlowState.data != 0) {
            self[2] = 6;
            return;
        }
        gMenuWidgetTimedEntryFlowState.data = Mem_AllocFromHeap(0, sizeof(MenuWidgetTimedEntryFlowData), 5, 1);
        MI_CpuFill8(gMenuWidgetTimedEntryFlowState.data, 0, sizeof(MenuWidgetTimedEntryFlowData));
        MI_CpuCopy8(gMenuWidgetHostListInitialStateTemplate, gMenuWidgetTimedEntryFlowState.data, MENU_WIDGET_TIMED_ENTRY_FLOW_DATA_TEMPLATE_SIZE);
        MenuWidget_SetTextContentListGate(0);
        MenuWidget_SetMessageImageListBuiltFlag(0);
        EventScript_SetOverlayLoadHandshakeState(2);
        self[2] = 2;
        return;
    case 2:
        if (EventScript_IsQueueActive() != 0) return;
        self[2] = 3;
    case 3:
        if (EventScript_IsQueueActive() != 0) return;
        MenuWidget_CreateTimedEntryFlowIfAbsent();
        self[2] = 4;
    case 4:
        scriptMode = 1;
        flowStatus = MenuWidget_GetTimedEntryFlowStatus();
        if (flowStatus == 3) return;
        switch (flowStatus) {
        case 0:

            MenuWidget_SetTextContentListGate(0);
            MenuWidget_SetMessageImageListBuiltFlag(0);
            if (gMenuWidgetTimedEntryFlowState.data != 0) {
                if (gMenuWidgetTimedEntryFlowState.data != 0) Mem_Free(gMenuWidgetTimedEntryFlowState.data);
                gMenuWidgetTimedEntryFlowState.data = 0;
            }
            UiTextPanel_ReleaseGroup();
            UiResource_FreeLoadedData(gUiWindowSharedHelpLayoutResource);
            gUiWindowSharedHelpLayoutResource = 0;
            MsgGroup_Unload(0x11);
            UiTextPanel_SetGroupOffset(2, 0, 0);
            Overlay_UnloadCurrent();
            Graphics_SetNextScreenFadeSuppressed(2, 1);
            scriptMode = 1;
            self[2] = 10;
            break;
        case 1: {
            MenuEntryDefinition *entryDefinition = SystemData_GetMenuEntryDefinition(gMenuWidgetTimedEntryFlowState.data->selectedValue);
            gMenuWidgetTimedEntryFlowState.data->detailMessageOffset = entryDefinition->detailMessageOffset;
            self[2] = 5;
            scriptMode = 8;
            break;
        }
        }
        MenuWidget_RequestTimedEntryFlowDestroy();
        EventScript_StartQueuedModeScript(scriptMode);
        return;
    case 5:
        if (MenuGraphics_BeginSharedSubDisplaySetup() == 0) return;
        messageId = gMenuWidgetTimedEntryFlowState.data->detailMessageOffset + 0x8b;
        messageId += 0x4200;
        MenuGraphics_StartSubDisplayMessageTransition((u16)messageId);
        self[2] = 7;
        return;
    case 6:
        if (MenuGraphics_BeginSharedSubDisplaySetup() == 0) return;
        messageId = gMenuWidgetTimedEntryFlowState.data->detailMessageOffset + 0x8b;
        messageId += 0x4200;
        MenuGraphics_StartSubDisplayMessageTransition((u16)messageId);
        EventScript_SetOverlayLoadHandshakeState(2);
        self[2] = 7;
    case 7:
        if (MenuGraphics_PollSharedResourceFadeIn() == 0) return;
        if (EventScript_IsQueueActive() != 0) return;
        ClanPub_Create(gMenuWidgetTimedEntryFlowState.data->selectedValue, gMenuWidgetTimedEntryFlowState.data->clanPubSnapshotAddress);
        self[2] = 8;
    case 8:
        gMenuWidgetTimedEntryFlowState.data->clanPubCloseStatus = ClanPub_GetCloseStatus();
        if (gMenuWidgetTimedEntryFlowState.data->clanPubCloseStatus == 0) return;
        ClanPub_CopySnapshot(gMenuWidgetTimedEntryFlowState.data->clanPubSnapshot);
        ClanPub_DestroyIfClosed();
        self[2] = 9;
    case 9:
        if (MenuGraphics_FinishSubDisplayShutdownAndStartSceneTask() == 0) return;
        if (gMenuWidgetTimedEntryFlowState.data->clanPubCloseStatus == 2) {
            gMenuWidgetTimedEntryFlowState.data->clanPubSnapshotAddress = (u32)gMenuWidgetTimedEntryFlowState.data->clanPubSnapshot;
            UiTextPanel_ReleaseGroup();
            UiResource_FreeLoadedData(gUiWindowSharedHelpLayoutResource);
            gUiWindowSharedHelpLayoutResource = 0;
            MsgGroup_Unload(0x11);
            UiTextPanel_SetGroupOffset(2, 0, 0);
            Overlay_UnloadCurrent();
            self[2] = 10;
            scriptMode = 10;
        } else {
            gMenuWidgetTimedEntryFlowState.data->clanPubSnapshotAddress = 0;
            self[2] = 3;
            scriptMode = 9;
        }
        EventScript_StartQueuedModeScript(scriptMode);
        return;
    case 10:
        break;
    }
}
