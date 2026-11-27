#include "types.h"
typedef struct { u8 choiceType; u8 resolvedChoiceType; u8 contentSelector; u8 contentResultCode; u16 selectedValue; u8 pad6[0x456]; u32 compositePageSelection; } TimedEntryFlowDataView;
typedef struct { u16 messageIdOverride; u16 pada; u32 fl0 : 1; u32 fl1 : 1; u32 pad : 30; } TimedMessageHostOptions;
typedef struct { u32 listSelectionSteppingEnabled : 1; u32 pad : 31; } CompositeMenuInputOptions;
typedef struct {
    u8 pad0[0x7c];
    u8 flowState;
    u8 pad7d;
    u8 requirementMessageMode;
    u8 pad7f;
    u8 entryDeficitCode;
    u8 pad81;
    u8 messageResumeMode;
    u8 pad83;
    u32 pad84_0 : 3;
    s32 listSelectionSteppingEnabled : 1;
    u32 pad84_4 : 1;
    u32 screenFadeWaitPending : 1;
    u32 pad84_6 : 26;
    u8 packedChoiceAvailabilityStorage[0x20];
    u8 requirementValueMode;
    u8 pada9[3];
    u32 numberAdjustmentAmount;
    u8 inventoryAdjustmentCount;
    u8 padb1[9];
    u8 valueRequirementCount;
    u8 padbb[0xd];
    void *timedMessageHost;
    void *packedChoiceHost;
    void *listSelectionHost;
    void *compositeMenu;
    void *messageRequestHost;
} TimedEntryFlowWindowView;
extern struct { u32 pad; TimedEntryFlowDataView *p; } gMenuWidgetTimedEntryFlowState[];
extern u8 gMenuWidgetTimedEntryRequirementMessagePresetStorage[][3];
extern char abs_0000b00a[];
extern char abs_0000b05f[];
extern char abs_0000aff1[];
extern void MI_CpuFill8(void *, u32, u32);
extern void *MenuWidget_CreateTimedMessageHost(s32, void *);
extern void MenuWidget_InitializeHostChoiceSelection(TimedEntryFlowWindowView *);
extern void MenuWidget_SetNestedListHitTestEnabled(void *, s32);
extern void *MenuWidget_CreateMessageRequestHost(u32);
extern void *MenuWidget_CreatePackedChoiceHost(u32, void *, void *);
extern s32 MenuWidget_GetPackedChoiceCodeByType(void *, u32);
extern void MenuWidget_RequestMessageHostClose(void *);
extern void MenuWidget_Dismiss(void *);
extern void *MenuWidget_CreateListSelectionHost(u32, void *, u32);
extern void MenuWidget_CloseTree(void *);
extern s32 MenuWidget_CanStepHostListSelection(TimedEntryFlowWindowView *);
extern void *MenuWidget_CreateCompositeMenu(u32, u32, void *, u32);
extern s32 MenuWidget_BuildEntryGroupDisplayData(u32, void *, s32);
extern void Text_SetEntryDetailSubstitutions(void *);
extern void UiWindow_RequestDefaultNumericWindowClose(void);
extern void MenuWidget_SetTimedMessageHostMessageId(void *, u32);
extern void MenuWidget_SetTimedMessageHostPreset(void *, s32);
extern void Sound_PlayMenuEffect(s32);
extern void Graphics_RequestScreenFade(s32, s32, s32, s32);
extern void MenuWidget_EnsureDefaultNumericWindow(TimedEntryFlowWindowView *);

s32 MenuWidget_EnterTimedEntryFlowState(TimedEntryFlowWindowView *flowWindow, u32 nextState)
{
    TimedMessageHostOptions initialMessageOptions;
    TimedMessageHostOptions choiceMessageOptions;
    CompositeMenuInputOptions compositeOptions;
    TimedEntryFlowDataView *flowData;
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
        flowWindow->packedChoiceHost = MenuWidget_CreatePackedChoiceHost(gMenuWidgetTimedEntryFlowState[0].p->choiceType, flowWindow->packedChoiceAvailabilityStorage - 0, flowWindow->timedMessageHost);
        break;
    case 4: {
        s32 choiceMessageId;
        MenuWidget_InitializeHostChoiceSelection(flowWindow);
        choiceMessageId = MenuWidget_GetPackedChoiceCodeByType(flowWindow->packedChoiceAvailabilityStorage, gMenuWidgetTimedEntryFlowState[0].p->choiceType);
        MI_CpuFill8(&choiceMessageOptions, 0, 8);
        choiceMessageOptions.fl0 = 1;
        choiceMessageOptions.fl1 = 1;
        choiceMessageOptions.messageIdOverride = choiceMessageId;
        flowWindow->timedMessageHost = MenuWidget_CreateTimedMessageHost(2, &choiceMessageOptions);
        break;
    }
    case 5:
        flowWindow->packedChoiceHost = MenuWidget_CreatePackedChoiceHost(gMenuWidgetTimedEntryFlowState[0].p->choiceType, flowWindow->packedChoiceAvailabilityStorage, flowWindow->timedMessageHost);
        break;
    case 7:
        MenuWidget_RequestMessageHostClose(flowWindow->packedChoiceHost);
        MenuWidget_RequestMessageHostClose(flowWindow->timedMessageHost);
        break;
    case 8:
        if (flowWindow->listSelectionHost != 0) MenuWidget_Dismiss(flowWindow->listSelectionHost);
        flowWindow->listSelectionHost = MenuWidget_CreateListSelectionHost(gMenuWidgetTimedEntryFlowState[0].p->resolvedChoiceType, (u8 *)gMenuWidgetTimedEntryFlowState[0].p + 0xc, *(u32 *)((u8 *)gMenuWidgetTimedEntryFlowState[0].p + 0x454));
        break;
    case 10:
        MenuWidget_CloseTree(flowWindow->listSelectionHost);
        break;
    case 11:
        if (flowWindow->compositeMenu != 0) MenuWidget_Dismiss(flowWindow->compositeMenu);
        MI_CpuFill8(&compositeOptions, 0, 4);
        flowWindow->listSelectionSteppingEnabled = MenuWidget_CanStepHostListSelection(flowWindow);
        flowData = gMenuWidgetTimedEntryFlowState[0].p;
        compositeOptions.listSelectionSteppingEnabled = flowWindow->listSelectionSteppingEnabled;
        flowWindow->compositeMenu = MenuWidget_CreateCompositeMenu(flowData->contentSelector, flowData->selectedValue, &compositeOptions, flowData->compositePageSelection);
        break;
    case 13:
        MenuWidget_CloseTree(flowWindow->compositeMenu);
        break;
    case 14: {
        s32 useRequirementMessageSelection;
        u32 timedMessagePreset;
        useRequirementMessageSelection = 1;
        flowWindow->entryDeficitCode = MenuWidget_BuildEntryGroupDisplayData(gMenuWidgetTimedEntryFlowState[0].p->selectedValue, flowWindow->packedChoiceAvailabilityStorage + 0x20 - 0 , 0);
        if (gMenuWidgetTimedEntryFlowState[0].p->contentResultCode == 4) useRequirementMessageSelection = 0;
        if (useRequirementMessageSelection != 0 && flowWindow->entryDeficitCode != 0) MenuWidget_BuildEntryGroupDisplayData(gMenuWidgetTimedEntryFlowState[0].p->selectedValue, (u8 *)flowWindow + 0xa8, 1);
        Text_SetEntryDetailSubstitutions((u8 *)flowWindow + 0xa8);
        if (useRequirementMessageSelection != 0) {
            switch (flowWindow->entryDeficitCode) {
            case 0:
                if (flowWindow->numberAdjustmentAmount == 0) {
                    timedMessagePreset = 3;
                } else {
                    timedMessagePreset = gMenuWidgetTimedEntryRequirementMessagePresetStorage[flowWindow->requirementValueMode][flowWindow->inventoryAdjustmentCount];
                }
                break;
            case 1:
                if (flowWindow->requirementValueMode == 1) timedMessagePreset = 0x11; else timedMessagePreset = 0xa;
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
                timedMessagePreset = (u8)(flowWindow->valueRequirementCount + 0xc);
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
        flowWindow->screenFadeWaitPending = 0;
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
