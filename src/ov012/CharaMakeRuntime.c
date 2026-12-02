#include "pad.h"
#include "chara_make.h"
#include "name_entry_input_presets.h"
#include "unit_data.h"

CharaMakeState *gCharaMakeState;

typedef struct { u32 x; void *resourceName; u8 allocationMode; u8 firstTexturePreloadSelector; u8 secondTexturePreloadSelector; u8 thirdTexturePreloadSelector; } CharaMakeLoadDescriptorAccess;

extern char gCharaMakeDslResourceName[];
extern void *Mem_AllocFromHeap(s32, s32, s32, s32);
extern void MI_CpuFill8(void *, u32, u32);
extern void UiDsl_InitLoadDescriptor(void *);
extern u32 UiDsl_SubmitLoadDescriptor(void *);

CharaMakeState *CharaMake_GetOrCreateState(void) {
    CharaMakeLoadDescriptorAccess loadDescriptor;
    CharaMakeState *state;
    if (gCharaMakeState == 0) {
        state = Mem_AllocFromHeap(5, sizeof(CharaMakeState), 2, 1);
        MI_CpuFill8(state, 0, sizeof(CharaMakeState));
        UiDsl_InitLoadDescriptor(&loadDescriptor);
        loadDescriptor.resourceName = gCharaMakeDslResourceName;
        loadDescriptor.allocationMode = 2;
        loadDescriptor.firstTexturePreloadSelector = 1;
        loadDescriptor.secondTexturePreloadSelector = 3;
        loadDescriptor.thirdTexturePreloadSelector = 2;
        state->resourceHandle = UiDsl_SubmitLoadDescriptor(&loadDescriptor);
        state->choiceStepCount = CHARA_MAKE_CHOICE_STEP_COUNT;
        state->choiceStep = 0;
        state->choiceOpacityBits = 0;
        state->messageIndex = 0;
        state->choiceInputEnabled = 0;
        state->choiceConfirmed = 0;
        gCharaMakeState = state;
    }
    return gCharaMakeState;
}

extern void UiResource_FreeLoadedData(u32);
extern void Mem_Free(void *);

void CharaMake_ReleaseState(void) {
    CharaMakeState *state = gCharaMakeState;
    if (state == 0) return;
    if (state->resourceHandle != 0) {
        UiResource_FreeLoadedData(state->resourceHandle);
        state->resourceHandle = 0;
    }
    Mem_Free(state);
    gCharaMakeState = 0;
}

extern void CharaMake_HandleSharedImageWindowMessage(void);
extern void CharaMake_HandleChoiceStepWindowMessage(void);
extern void CharaMake_UpdateChoiceRowImages(void);
extern void CharaMake_HandleChoiceListWindowMessage(void);
extern UiObj *UiObj_Create(s32, s32, void *, void *);
extern void UiObj_ShowTree(UiObj *);

void CharaMake_CreateWindows(CharaMakeState *state) {
    CharaMakeWindowInitMessage createArgs;
    CharaMakeWindowConfig windowConfig;
    MI_CpuFill8(&windowConfig, 0, sizeof(CharaMakeWindowConfig));
    createArgs.messageId = 0;
    createArgs.resourceHandle = state->resourceHandle;
    createArgs.config = &windowConfig;
    windowConfig.state = state;
    windowConfig.layoutSelector = 1;
    windowConfig.imageElementId = 0;
    windowConfig.unk_08 = -1;
    state->windows[CHARA_MAKE_WINDOW_FIRST_IMAGE] = UiObj_Create(0, sizeof(CharaMakeImageWindow), CharaMake_HandleSharedImageWindowMessage, &createArgs);
    windowConfig.layoutSelector = 2;
    windowConfig.unk_08 = -1;
    state->windows[CHARA_MAKE_WINDOW_CHOICE_STEP] = UiObj_Create(0, sizeof(CharaMakeChoiceStepWindow), CharaMake_HandleChoiceStepWindowMessage, &createArgs);
    windowConfig.layoutSelector = 3;
    windowConfig.imageElementId = 0;
    windowConfig.unk_08 = -1;
    state->windows[CHARA_MAKE_WINDOW_SECOND_IMAGE] = UiObj_Create(0, sizeof(CharaMakeImageWindow), CharaMake_HandleSharedImageWindowMessage, &createArgs);
    windowConfig.layoutSelector = 4;
    windowConfig.listElementId = 0;
    windowConfig.itemDrawCallback = (UiListDrawCallback)CharaMake_UpdateChoiceRowImages;
    windowConfig.imageElementId = -1;
    windowConfig.unk_08 = -1;
    state->windows[CHARA_MAKE_WINDOW_CHOICE_LIST] = UiObj_Create(0, sizeof(CharaMakeChoiceListWindow), CharaMake_HandleChoiceListWindowMessage, &createArgs);
    windowConfig.layoutSelector = 6;
    windowConfig.imageElementId = 0;
    windowConfig.unk_08 = 0xc;
    state->pendingMessageWindow = UiObj_Create(0, sizeof(CharaMakeImageWindow), CharaMake_HandleSharedImageWindowMessage, &createArgs);
    UiObj_ShowTree(state->windows[CHARA_MAKE_WINDOW_FIRST_IMAGE]);
    UiObj_ShowTree(state->windows[CHARA_MAKE_WINDOW_CHOICE_STEP]);
    UiObj_ShowTree(state->windows[CHARA_MAKE_WINDOW_SECOND_IMAGE]);
    UiObj_ShowTree(state->windows[CHARA_MAKE_WINDOW_CHOICE_LIST]);
}

extern void UiObj_RequestDestroy(UiObj *);

void CharaMake_RequestWindowDestruction(CharaMakeState *state) {
    s32 windowIndex = 0;
    goto cond;
body:
    if (state->windows[windowIndex] != 0) UiObj_RequestDestroy(state->windows[windowIndex]);
    windowIndex++;
cond:
    if (windowIndex < CHARA_MAKE_WINDOW_COUNT) goto body;
}

extern void UiObj_Destroy(UiObj *);

void CharaMake_DestroyWindows(CharaMakeState *state) {
    s32 windowIndex = 0;
    goto cond;
body:
    if (state->windows[windowIndex] != 0) UiObj_Destroy(state->windows[windowIndex]);
    windowIndex++;
cond:
    if (windowIndex < CHARA_MAKE_WINDOW_COUNT) goto body;
}

extern s32 UiObj_TestRegistryAbsence(UiObj *);

s32 CharaMake_PollWindowDestruction(CharaMakeState *state) {
    s32 windowIndex = 0;
    UiObj *z = 0;
    goto cond;
body:
    if (state->windows[windowIndex] != 0) {
        if (UiObj_TestRegistryAbsence(state->windows[windowIndex]) == 0) return 0;
        state->windows[windowIndex] = z;
    }
    windowIndex++;
cond:
    if (windowIndex < CHARA_MAKE_WINDOW_COUNT) goto body;
    return 1;
}

extern UiElement *UiElement_FindById(void *, s32);
extern void UiText_SetPaletteIndex(UiElement *, s32);
extern u32 Msg_GetString(u32, s32, s32);
extern u32 Text_GetNextSegment(u32);
extern void UiText_SetString(UiElement *, u32, s32);

void CharaMake_UpdateMessageText(CharaMakeState *state) {
    UiObj *messageWindow = state->windows[CHARA_MAKE_WINDOW_MESSAGE];
    UiElement *singleTextElement, *firstSegmentElement, *secondSegmentElement;
    u32 messageText, secondSegment;
    if (messageWindow == 0) return;
    singleTextElement = UiElement_FindById(&messageWindow->elementStorage, 0xc);
    singleTextElement->flagsWord &= ~UI_ELEMENT_FLAG_VISIBLE;
    firstSegmentElement = UiElement_FindById(&messageWindow->elementStorage, 0xd);
    firstSegmentElement->flagsWord &= ~UI_ELEMENT_FLAG_VISIBLE;
    secondSegmentElement = UiElement_FindById(&messageWindow->elementStorage, 0xe);
    secondSegmentElement->flagsWord &= ~UI_ELEMENT_FLAG_VISIBLE;
    UiText_SetPaletteIndex(singleTextElement, 8);
    UiText_SetPaletteIndex(firstSegmentElement, 8);
    UiText_SetPaletteIndex(secondSegmentElement, 8);
    secondSegment = 0;
    if (state->messageIds[state->messageIndex] == CHARA_MAKE_NO_MESSAGE) return;
    messageText = Msg_GetString(state->messageIds[state->messageIndex], 0, 0);
    if (messageText != 0) secondSegment = Text_GetNextSegment(messageText);
    if (messageText != 0 && secondSegment != 0) {
        UiText_SetString(firstSegmentElement, messageText, 0);
        UiText_SetString(secondSegmentElement, secondSegment, 0);
        firstSegmentElement->flagsWord |= UI_ELEMENT_FLAG_VISIBLE;
        secondSegmentElement->flagsWord |= UI_ELEMENT_FLAG_VISIBLE;
    } else {
        UiText_SetString(singleTextElement, messageText, 0);
        singleTextElement->flagsWord |= UI_ELEMENT_FLAG_VISIBLE;
    }
}

extern void UiList_SetScrollAndSelection(UiList *, s32, s32, s32);

void CharaMake_ResetChoiceListPosition(CharaMakeState *state) {
    CharaMakeChoiceListWindow *choiceWindow = (CharaMakeChoiceListWindow *)state->windows[CHARA_MAKE_WINDOW_CHOICE_LIST];
    if (choiceWindow == 0) return;
    UiList_SetScrollAndSelection(choiceWindow->list, 0, 0, 0);
}

#pragma push
typedef struct {
    u16 firstMessageId;
    u16 secondMessageId;
} CharaMakeChoiceResultMessageIds;

typedef struct {
    union {
        CharaMakeChoiceResultMessageIds choices[3];
        u16 messageIds[6];
    };
    u32 unreferencedWord;
    NameEntryInputPresetStorage nameEntry;
} CharaMakeChoiceResultMessages;
SYSTEM_DATA_ASSERT_SIZE(CharaMakeChoiceResultMessages, 0xfc);

extern const CharaMakeChoiceResultMessages gCharaMakeFirstChoiceResultFirstMessageId;
extern const u16 gCharaMakeFirstChoiceResultSecondMessageId[];
extern void SaveData_AdjustByteCounterZero(u32);
extern void SaveData_AdjustByteCounterOne(u32);
extern void SaveData_AdjustByteCounterTwo(u32);
extern void SaveData_AdjustByteCounterThree(u32);
extern void SaveData_SetFlag(u32, s32);

#pragma opt_propagation off
void CharaMake_ApplyChoiceResult(CharaMakeState *state) {
    s32 key;
    s32 resultRecordIndex;
    s32 z;
    CharaMakeChoiceResultData *resultRecord;
    u16 firstMessageId, secondMessageId;
    z = 0;
    state->windows[CHARA_MAKE_WINDOW_MESSAGE] = state->pendingMessageWindow;
    state->pendingMessageWindow = (UiObj *)z;
    UiObj_ShowTree(state->windows[CHARA_MAKE_WINDOW_MESSAGE]);
    firstMessageId = gCharaMakeFirstChoiceResultFirstMessageId.messageIds[state->selectedChoices[2] * 2];
    secondMessageId = gCharaMakeFirstChoiceResultSecondMessageId[state->selectedChoices[2] * 2];
    state->messageIds[0] = firstMessageId;
    state->messageIds[1] = secondMessageId;
    state->messageIds[2] = CHARA_MAKE_NO_MESSAGE;
    key = z + state->selectedChoices[0] * 100;
    key += state->selectedChoices[1] * 10;
    key += state->selectedChoices[2];
    resultRecordIndex = 0;
    goto cond;
body:
    resultRecord = CharaMake_GetChoiceResultData(resultRecordIndex);
    if (resultRecord->key == key) {
        SaveData_AdjustByteCounterZero(resultRecord->counterZeroDelta);
        SaveData_AdjustByteCounterOne(resultRecord->counterOneDelta);
        SaveData_AdjustByteCounterTwo(resultRecord->counterTwoDelta);
        SaveData_AdjustByteCounterThree(resultRecord->counterThreeDelta);
        if (resultRecord->saveFlagIds[0] != 0) SaveData_SetFlag(resultRecord->saveFlagIds[0], 1);
        if (resultRecord->saveFlagIds[1] != 0) SaveData_SetFlag(resultRecord->saveFlagIds[1], 1);
        if (resultRecord->saveFlagIds[2] != 0) SaveData_SetFlag(resultRecord->saveFlagIds[2], 1);
        if (resultRecord->saveFlagIds[3] != 0) SaveData_SetFlag(resultRecord->saveFlagIds[3], 1);
        if (resultRecord->saveFlagIds[4] != 0) SaveData_SetFlag(resultRecord->saveFlagIds[4], 1);
        return;
    }
    resultRecordIndex++;
cond:
    if (resultRecordIndex < 0x1b) goto body;
}
#pragma pop

extern s32 UiResource_AreLoadsComplete(void);

extern u32 Touch_GetFlags(void);
extern s32 Touch_GetPos(u8 *, u8 *);

void CharaMake_StateStep(u32 *self) {
    CharaMakeState *state = gCharaMakeState;
    u8 touchX, touchY;
    s32 advanceInputBits;
    switch (self[2]) {
    case 3:
        CharaMake_GetOrCreateState();
        self[2] = 6;
        break;
    case 5:
        CharaMake_DestroyWindows(state);
        self[2] = 4;
        break;
    case 4:
        if (CharaMake_PollWindowDestruction(state) == 0) return;
        CharaMake_ReleaseState();
        self[2] = 1;
        break;
    case 6:
        if (UiResource_AreLoadsComplete() == 0) return;
        CharaMake_CreateWindows(state);
        state->choiceOpacity = 0;
        state->imageOpacity = 0;
        self[2] = 7;
        break;
    case 7:
        if (state->imageOpacity < 0x1f) state->imageOpacity = state->imageOpacity + 1;
        if (state->imageOpacity == 0x1f) self[2] = 0xa;
        break;
    case 8:
        if (state->imageOpacity > 0) state->imageOpacity = state->imageOpacity - 1;
        if (state->imageOpacity > 0) return;
        CharaMake_RequestWindowDestruction(state);
        self[2] = 9;
        break;
    case 9:
        if (CharaMake_PollWindowDestruction(state) == 0) return;
        CharaMake_ApplyChoiceResult(state);
        self[2] = 0xe;
        break;
    case 10:
        if (state->choiceOpacity < 0x1f) state->choiceOpacity = state->choiceOpacity + 2;
        if (state->choiceOpacity < 0x1f) return;
        state->choiceOpacity = 0x1f;
        state->choiceInputEnabled = 1;
        self[2] = 0xb;
        break;
    case 11:
        if (state->choiceInputEnabled != 0) return;
        state->stepFrameCount = 0;
        self[2] = 0xc;
        break;
    case 12:
        if (state->stepFrameCount < 0x20) state->stepFrameCount = state->stepFrameCount + 1;
        if (state->stepFrameCount != 0x1f) return;
        state->choiceOpacity = 0x1f;
        self[2] = 0xd;
        break;
    case 13:
        if (state->choiceOpacity > 0) state->choiceOpacity = state->choiceOpacity - 1;
        if (state->choiceOpacity == 0) {
            CharaMake_ResetChoiceListPosition(state);
            state->choiceStep = state->choiceStep + 1;
            state->choiceConfirmed = 0;
            state->choiceOpacity = 0;
            self[2] = 0xa;
        }
        if (state->choiceStep >= state->choiceStepCount) self[2] = 8;
        break;
    case 14:
        if (state->imageOpacity < 0x1f) state->imageOpacity = state->imageOpacity + 2;
        if (state->imageOpacity < 0x1f) return;
        state->imageOpacity = 0x1f;
        self[2] = 0x11;
        break;
    case 15:
        if (state->imageOpacity > 0) state->imageOpacity = state->imageOpacity - 2;
        if (state->imageOpacity > 0) return;
        state->imageOpacity = 0;
        CharaMake_RequestWindowDestruction(state);
        self[2] = 0x10;
        break;
    case 16:
        if (CharaMake_PollWindowDestruction(state) != 0) self[2] = 5;
        break;
    case 17:
        CharaMake_UpdateMessageText(state);
        state->stepFrameCount = 0;
        self[2] = 0x12;
        break;
    case 18:
        if (state->stepFrameCount < 0x20) state->stepFrameCount = state->stepFrameCount + 1;
        if (state->stepFrameCount == 0x20) {
            advanceInputBits = Pad_GetPressed();
            if (Touch_GetFlags() & 2) {
                if (Touch_GetPos(&touchX, &touchY) != 0) advanceInputBits = 1;
            }
            if (advanceInputBits & 1) {
                state->messageIndex = state->messageIndex + 1;
                self[2] = 0x11;
            }
        }
        if (state->messageIndex != 2) return;
        CharaMake_UpdateMessageText(state);
        self[2] = 0xf;
        break;
    }
}

char gCharaMakeDslResourceName[12] = "cha_make";

/* The NameEntry focus readers also use offsets from the action presets. */
// linker-alias: gCharaMakeFirstChoiceResultSecondMessageId gCharaMakeFirstChoiceResultFirstMessageId 2 .rodata
// linker-alias: gCharaMakeLaterChoiceResultMessageStorage gCharaMakeFirstChoiceResultFirstMessageId 4 .rodata
// linker-alias: gNameEntryFirstActionVisualVariantCount gCharaMakeFirstChoiceResultFirstMessageId 0x10 .rodata
// linker-alias: gNameEntryFirstActionVisualVariantCountUnreferencedStorage gCharaMakeFirstChoiceResultFirstMessageId 0x11 .rodata
// linker-alias: gNameEntryFirstActionHiddenElementId gCharaMakeFirstChoiceResultFirstMessageId 0x12 .rodata
// linker-alias: gNameEntryFirstActionVisualElementIds gCharaMakeFirstChoiceResultFirstMessageId 0x14 .rodata
// linker-alias: gNameEntryFirstActionVisualElementIdsUnreferencedStorage gCharaMakeFirstChoiceResultFirstMessageId 0x1c .rodata
// linker-alias: gNameEntrySecondActionVisualVariantCount gCharaMakeFirstChoiceResultFirstMessageId 0x24 .rodata
// linker-alias: gNameEntrySecondActionVisualVariantCountUnreferencedStorage gCharaMakeFirstChoiceResultFirstMessageId 0x25 .rodata
// linker-alias: gNameEntrySecondActionHiddenElementId gCharaMakeFirstChoiceResultFirstMessageId 0x26 .rodata
// linker-alias: gNameEntrySecondActionVisualElementIds gCharaMakeFirstChoiceResultFirstMessageId 0x28 .rodata
// linker-alias: gNameEntrySecondActionVisualElementIdsUnreferencedStorage gCharaMakeFirstChoiceResultFirstMessageId 0x30 .rodata
// linker-alias: gNameEntryFirstKeyboardLayoutVariantLimit gCharaMakeFirstChoiceResultFirstMessageId 0x38 .rodata
// linker-alias: gNameEntryFirstKeyboardLayoutVariantLimitUnreferencedStorage gCharaMakeFirstChoiceResultFirstMessageId 0x39 .rodata
// linker-alias: gNameEntryFirstKeyboardLayoutMessageBases gCharaMakeFirstChoiceResultFirstMessageId 0x3a .rodata
// linker-alias: gNameEntryFirstLayoutSelectorHiddenElementId gCharaMakeFirstChoiceResultFirstMessageId 0x3e .rodata
// linker-alias: gNameEntryFirstLayoutSelectorVisualElementIds gCharaMakeFirstChoiceResultFirstMessageId 0x40 .rodata
// linker-alias: gNameEntrySecondKeyboardLayoutVariantLimit gCharaMakeFirstChoiceResultFirstMessageId 0x48 .rodata
// linker-alias: gNameEntrySecondKeyboardLayoutVariantLimitUnreferencedStorage gCharaMakeFirstChoiceResultFirstMessageId 0x49 .rodata
// linker-alias: gNameEntrySecondKeyboardLayoutMessageBases gCharaMakeFirstChoiceResultFirstMessageId 0x4a .rodata
// linker-alias: gNameEntrySecondLayoutSelectorHiddenElementId gCharaMakeFirstChoiceResultFirstMessageId 0x4e .rodata
// linker-alias: gNameEntrySecondLayoutSelectorVisualElementIds gCharaMakeFirstChoiceResultFirstMessageId 0x50 .rodata
// linker-alias: gNameEntryThirdKeyboardLayoutVariantLimit gCharaMakeFirstChoiceResultFirstMessageId 0x58 .rodata
// linker-alias: gNameEntryThirdKeyboardLayoutVariantLimitUnreferencedStorage gCharaMakeFirstChoiceResultFirstMessageId 0x59 .rodata
// linker-alias: gNameEntryThirdKeyboardLayoutMessageBase gCharaMakeFirstChoiceResultFirstMessageId 0x5a .rodata
// linker-alias: gNameEntryThirdKeyboardLayoutMessageBaseUnreferencedStorage gCharaMakeFirstChoiceResultFirstMessageId 0x5c .rodata
// linker-alias: gNameEntryThirdLayoutSelectorHiddenElementId gCharaMakeFirstChoiceResultFirstMessageId 0x5e .rodata
// linker-alias: gNameEntryThirdLayoutSelectorVisualElementIds gCharaMakeFirstChoiceResultFirstMessageId 0x60 .rodata
// linker-alias: gNameEntryLayout0WindowTransitionPreset gCharaMakeFirstChoiceResultFirstMessageId 0x68 .rodata
// linker-alias: gNameEntryModeTextMessageIds gCharaMakeFirstChoiceResultFirstMessageId 0x78 .rodata
// linker-alias: gNameEntryModeTextElementIds gCharaMakeFirstChoiceResultFirstMessageId 0x7c .rodata
// linker-alias: gNameEntryModeMessageTransitions gCharaMakeFirstChoiceResultFirstMessageId 0x80 .rodata
// linker-alias: gNameEntryKeyboardTransitions gCharaMakeFirstChoiceResultFirstMessageId 0x90 .rodata
// linker-alias: gNameEntryLayout10WindowTransitionPreset gCharaMakeFirstChoiceResultFirstMessageId 0xa0 .rodata
// linker-alias: gNameEntryLayoutSelectorTransitions gCharaMakeFirstChoiceResultFirstMessageId 0xb0 .rodata
// linker-alias: gNameEntryActionTransitions gCharaMakeFirstChoiceResultFirstMessageId 0xc0 .rodata
// linker-alias: gNameEntryTextSlotsTransitionPreset gCharaMakeFirstChoiceResultFirstMessageId 0xd0 .rodata
// linker-alias: gNameEntryActionFocusKeyboardRowRangesAndDefaults gCharaMakeFirstChoiceResultFirstMessageId 0xe0 .rodata
// linker-alias: gNameEntryLayoutFocusKeyboardColumns gCharaMakeFirstChoiceResultFirstMessageId 0xe6 .rodata
// linker-alias: gNameEntryTextSlotFocusKeyboardColumns gCharaMakeFirstChoiceResultFirstMessageId 0xe9 .rodata
// linker-alias: gNameEntryTextSlotFocusKeyboardColumnsUnreferencedStorage gCharaMakeFirstChoiceResultFirstMessageId 0xf9 .rodata
const CharaMakeChoiceResultMessages gCharaMakeFirstChoiceResultFirstMessageId = {
    {{{48031, 48032}, {48033, 48034}, {48035, 48036}}},
    1,
    {
        {
            {1, 0, 12, {{13, 14, 15, 22}, {0, 0, 0, 0}}},
            {1, 0, 16, {{17, 18, 19, 23}, {0, 0, 0, 0}}},
        },
        {
            {2, 0, {19000, 22000}, 0, {2, 10}, {1, 9}},
            {2, 0, {20000, 23000}, 3, {5, 12}, {4, 11}},
            {1, 0, {21000, 0}, 6, {8, 14}, {7, 13}},
        },
        {{{16, 0, -384, 0, 0}, {16, 0, -384, 0, 0}}},
        {9125, 9126},
        {1, 3},
        {{{16, 0, -384, 0, 0}, {16, 0, -384, 0, 0}}},
        {{{16, 0, -384, 0, 0}, {16, 0, -384, 0, 0}}},
        {{{16, 0, -384, 0, 0}, {16, 0, -384, 0, 0}}},
        {{{16, 0, -384, 0, 0}, {16, 0, -384, 0, 0}}},
        {{{16, 0, -384, 0, 0}, {16, 0, -384, 0, 0}}},
        {{{16, 0, 48, 0, 0}, {16, 0, 48, 0, 0}}},
        {{{4, 4, 4}, {5, 6, 6}}},
        {{0, 3, 6}},
        {{2, 3, 4, 5, 6, 7, 8, 9, 9, 9, 9, 9, 9, 9, 9, 9}},
        {0, 0, 0},
    },
};
