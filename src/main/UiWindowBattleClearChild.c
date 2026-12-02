#include "ui_object.h"

typedef struct UiSequenceCommand {
    u8 commandType;
    u8 pad[3];
    u32 operand;
} UiSequenceCommand;

enum {
    BATTLE_CLEAR_CHILD_FADE_IN = 2,
    BATTLE_CLEAR_CHILD_FADE_OUT = 3,
    BATTLE_CLEAR_CHILD_WAIT_FOR_ADVANCE = 8,
    BATTLE_CLEAR_CHILD_HIDE = 9,
};

UiSequenceCommand gUiWindowBattleClearSequenceChildCommands[4] = {
    {BATTLE_CLEAR_CHILD_FADE_IN, {0, 0, 0}, 15},
    {BATTLE_CLEAR_CHILD_WAIT_FOR_ADVANCE, {0, 0, 0}, 0},
    {BATTLE_CLEAR_CHILD_FADE_OUT, {0, 0, 0}, 30},
    {BATTLE_CLEAR_CHILD_HIDE, {0, 0, 0}, 0},
};

typedef struct {
    UiObj base;
    u32 requestOwnerAddress;
    u8 requestKind;
    u8 pad81;
    u8 relativePolygonIdOverride;
    u8 pad83[0x98 - 0x83];
    u32 layoutResource;
    u8 pad9c[0xac - 0x9c];
    u32 displayVariantIndex;
} BattleClearChildWindow;

extern void UiWindow_SetLayoutId(void *requestWindow, s32 layoutId);
extern void UiSequence_SetCommands(u8 *object, u32 commandAddress, u8 commandCount);
extern void UiWindow_OpenRequest(void *requestWindow);
extern UiElement *UiElement_FindById(void *elementStorage, s32 elementId);

void UiWindow_BeginBattleClearSequenceChild(BattleClearChildWindow *window)
{
    UiElement *element;

    UiWindow_SetLayoutId(window, 0);
    UiSequence_SetCommands((u8 *)window, (u32)gUiWindowBattleClearSequenceChildCommands, 4);
    UiWindow_OpenRequest(window);
    switch (window->displayVariantIndex) {
    case 0:
        element = UiElement_FindById(&window->base.elementStorage, 0);
        element->flagsWord &= ~UI_ELEMENT_FLAG_VISIBLE;
        break;
    case 1:
        element = UiElement_FindById(&window->base.elementStorage, 1);
        element->flagsWord &= ~UI_ELEMENT_FLAG_VISIBLE;
        break;
    }
}

typedef struct {
    u32 messageId;
    void **argument;
} BattleClearChildMessage;

typedef struct {
    u32 layoutResource;
    u8 pad4[2];
    u8 relativePolygonIdOverride;
    u8 requestKind;
} BattleClearChildInlineParametersView;

typedef struct {
    BattleClearChildInlineParametersView *inlineCreationParameters;
    u32 *requestCreationData;
    u32 sequenceOwner;
} BattleClearChildCreationArgumentsView;

extern void UiWindow_ResetRequestState(void *requestWindow);
extern void UiSequence_ProcessCommands(void *sequenceObject);
extern u32 Stub_ReturnZero(void *o, s32 v);

u32 UiWindow_HandleBattleClearSequenceChildMessage(BattleClearChildWindow *window, BattleClearChildMessage *message)
{
    switch (message->messageId) {
    case 1: {
        BattleClearChildCreationArgumentsView *creationArguments = (BattleClearChildCreationArgumentsView *)message->argument;
        BattleClearChildInlineParametersView *inlineParameters = creationArguments->inlineCreationParameters;
        u32 *requestCreationData = creationArguments->requestCreationData;
        UiWindow_ResetRequestState(window);
        window->requestOwnerAddress = creationArguments->sequenceOwner;
        window->requestKind = inlineParameters->requestKind;
        window->relativePolygonIdOverride = inlineParameters->relativePolygonIdOverride;
        window->layoutResource = inlineParameters->layoutResource;
        window->displayVariantIndex = *requestCreationData;
        UiWindow_BeginBattleClearSequenceChild(window);
        break;
    }
    case 8:
        UiSequence_ProcessCommands(window);
        break;
    default:
        return Stub_ReturnZero(window, 0);
    }
    return 0;
}

typedef struct {
    u32 a;
    void *argument;
    u32 c;
} BattleClearChildInitMessage;

extern void *UiObj_Create(void *objectStorage, u32 size, u32 handlerAddress, void *initMessage);

void UiWindow_CreateBattleClearSequenceChild(void *creationArguments)
{
    BattleClearChildInitMessage initMessage;

    initMessage.argument = creationArguments;
    UiObj_Create(0, 0xb0, (u32)UiWindow_HandleBattleClearSequenceChildMessage, &initMessage);
}
