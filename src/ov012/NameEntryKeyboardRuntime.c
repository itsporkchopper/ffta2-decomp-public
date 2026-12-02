#include "pad.h"
#include "name_entry_input_presets.h"
#include "ui_object_message_template.h"

typedef struct {
    u16 variantMessageBases[8];
} NameEntryKeyboardMessageBaseRow;

extern NameEntryKeyboardMessageBaseRow gNameEntryFirstKeyboardLayoutMessageBases[];
extern void *UiElement_FindById(void *elementStorage, u32 elementId);
extern void UiList_SetScrollAndSelection(void *list, s32 firstVisibleIndex, s32 selectedIndex, s32 sendSelectionEvent);
extern s32 UiObj_CallHandler(void *object, void *message);


extern void UiText_SetMessage(UiElement *, u32, s32);
extern void Msg_GetString(u32, u8 *, u8 *);

s32 NameEntry_PrepareKeyboardCell(NameEntryKeyboardWindow *keyboard, u8 *cellElements, s32 unused, s32 cellIndex) {
    s32 indicatorVisible;
    UiElement *cellElement;
    u32 messageId;
    indicatorVisible = 0;
    if (keyboard->inputBlocked != 0 || cellIndex != keyboard->focusedCellIndex) indicatorVisible = 1;
    cellElement = UiElement_FindById(cellElements, 1);
    cellElement->visible = indicatorVisible;
    indicatorVisible = 0;
    if (keyboard->inputBlocked == 0) indicatorVisible = cellIndex == keyboard->focusedCellIndex;
    cellElement = UiElement_FindById(cellElements, 2);
    cellElement->visible = indicatorVisible;
    cellElement = UiElement_FindById(cellElements, 3);
    messageId = (u16)((u32)cellIndex + gNameEntryFirstKeyboardLayoutMessageBases[keyboard->gridLayout].variantMessageBases[keyboard->gridVariant]);
    if (keyboard->cellMessageRefreshPending != 0) {
        UiText_SetMessage(cellElement, messageId, 0);
        if (cellIndex == keyboard->keyboardCellCountBits - 1) keyboard->cellMessageRefreshPending = 0;
    } else {
        Msg_GetString(messageId, (u8 *)&((UiTextElement *)cellElement)->text, (u8 *)&((UiTextElement *)cellElement)->unk_1c);
    }
    return 1;
}


void NameEntry_SetKeyboardGridLayout(NameEntryKeyboardWindow *keyboard, u32 gridLayout) {
    if (gridLayout >= 3) return;
    if (gridLayout == keyboard->gridLayout) return;
    keyboard->gridLayout = gridLayout;
    keyboard->cellMessageRefreshPending = 1;
}


void NameEntry_SetKeyboardGridVariant(NameEntryKeyboardWindow *keyboard, u32 gridVariant) {
    u32 variantLimit;
    u32 gridLayout = keyboard->gridLayout;
    if (gridLayout >= 3) variantLimit = 0;
    else variantLimit = gNameEntryFirstKeyboardLayoutVariantLimit[gridLayout].variantLimit;
    if (gridVariant >= (u8)variantLimit) return;
    if (gridVariant == keyboard->gridVariant) return;
    keyboard->gridVariant = gridVariant;
    keyboard->cellMessageRefreshPending = 1;
}



void NameEntry_SetKeyboardFocus(NameEntryKeyboardWindow *keyboard, s32 row, s32 column) {
    if (row == -1 || column == -1) {
        keyboard->focusedRow = -1;
        keyboard->focusedColumn = -1;
        keyboard->focusedCellIndex = -1;
        return;
    }
    if (row < -1) return;
    if (row >= keyboard->visibleRowCount) return;
    if (column < -1) return;
    if (column >= keyboard->visibleColumnCount) return;
    keyboard->focusedRow = row;
    keyboard->focusedColumn = column;
    keyboard->focusedCellIndex = row * keyboard->visibleColumnCount + column;
    UiList_SetScrollAndSelection(keyboard->keyboardList, 0, keyboard->focusedCellIndex, 0);
}

typedef struct { s32 messageId; s32 sourceGroupAndDirection; u32 packedKeyboardFocus; } NameEntryKeyboardFocusNavigationMessage;




extern u32 Touch_GetFlags(void);
extern void UiList_HandleInput(UiList *, u32, u32, u32, u32);

void NameEntry_ProcessKeyboardInput(NameEntryKeyboardWindow *keyboardWindow) {
    u32 pressedKeys = Pad_GetPressed();
    u32 repeatKeys = Pad_GetRepeat();
    NameEntryKeyboardFocusNavigationMessage focusNavigationMessage;
    UiList *keyboardList;
    u32 pressedKeysForListInput, repeatKeysForListInput, heldKeysForListInput;
    if (keyboardWindow->inputBlocked != 0) return;
    if (keyboardWindow->focusedCellIndex == -1) return;
    if (keyboardWindow->focusedColumn == 0) {
        if (pressedKeys & 0x20) {
            focusNavigationMessage.messageId = 0x14;
            focusNavigationMessage.sourceGroupAndDirection = 0x20000;
            focusNavigationMessage.packedKeyboardFocus = keyboardWindow->focusedRow | (keyboardWindow->focusedColumn << 16);
            if (UiObj_CallHandler(keyboardWindow->parentWindow, &focusNavigationMessage) != 0) return;
        }
    } else if (keyboardWindow->focusedColumn == keyboardWindow->visibleColumnCount - 1) {
        if (repeatKeys & 0x10) {
            focusNavigationMessage.messageId = 0x14;
            focusNavigationMessage.sourceGroupAndDirection = 0x30000;
            focusNavigationMessage.packedKeyboardFocus = keyboardWindow->focusedRow | (keyboardWindow->focusedColumn << 16);
            if (UiObj_CallHandler(keyboardWindow->parentWindow, &focusNavigationMessage) != 0) return;
        }
    }
    if (keyboardWindow->focusedRow == 0) {
        if (repeatKeys & 0x40) {
            focusNavigationMessage.messageId = 0x14;
            focusNavigationMessage.sourceGroupAndDirection = 0;
            focusNavigationMessage.packedKeyboardFocus = keyboardWindow->focusedRow | (keyboardWindow->focusedColumn << 16);
            if (UiObj_CallHandler(keyboardWindow->parentWindow, &focusNavigationMessage) != 0) return;
        }
    } else if (keyboardWindow->focusedRow == keyboardWindow->visibleRowCount - 1) {
        if (repeatKeys & 0x80) {
            focusNavigationMessage.messageId = 0x14;
            focusNavigationMessage.sourceGroupAndDirection = 0x10000;
            focusNavigationMessage.packedKeyboardFocus = keyboardWindow->focusedRow | (keyboardWindow->focusedColumn << 16);
            if (UiObj_CallHandler(keyboardWindow->parentWindow, &focusNavigationMessage) != 0) return;
        }
    }
    keyboardList = keyboardWindow->keyboardList;
    pressedKeysForListInput = Pad_GetPressed();
    repeatKeysForListInput = Pad_GetRepeat();
    heldKeysForListInput = Pad_GetHeld();
    UiList_HandleInput(keyboardList, pressedKeysForListInput, repeatKeysForListInput, heldKeysForListInput, Touch_GetFlags());
}

#pragma push
#pragma opt_propagation off



typedef struct NameEntryKeyboardMessageView {
    s32 messageId;
    NameEntryKeyboardInitArgs *arg;
    s32 cellIndex;
} NameEntryKeyboardMessageView;



extern void UiElements_SetTextBufferSlotBlockCount(void *, u32);
extern UiLayoutHeader *UiElements_BuildFromLayout(void *, void *, u32, void *);
extern void UiObj_SetRect(NameEntryKeyboardWindow *, s32, s32, u32, u32);
extern void UiList_SetItemDrawCallback(UiList *, void *);
extern u8 UiList_GetVisibleRowCount(UiList *);
extern u8 UiList_GetVisibleColumnCount(UiList *);
extern void UiObj_ConfigureTransitions(NameEntryKeyboardWindow *, UiTransitionPreset *);
extern void UiObj_ShowTree(NameEntryKeyboardWindow *);
extern void UiObj_HideTree(NameEntryKeyboardWindow *);
extern void UiObj_Destroy(NameEntryKeyboardWindow *);
extern void Sound_PlayMenuEffect(u32);
extern s32 Stub_ReturnZero(NameEntryKeyboardWindow *, u32);

static inline UiLayoutHeader *BuildKeyboardWindowLayout(NameEntryKeyboardWindow *window, void *layoutResource) {
    if (window == 0) return 0;
    return UiElements_BuildFromLayout(&window->header.object.elementStorage, layoutResource, 0xb, window);
}

s32 NameEntry_HandleKeyboardWindowMessage(NameEntryKeyboardWindow *window, NameEntryKeyboardMessageView *message)
{
    NameEntryKeyboardInitArgs *initArgs;
    UiLayoutHeader *layoutRect;
    UiTransitionPreset transitions;
    s32 outgoingMessage[3];
    s32 focusRow, focusColumn;
    u32 d;

    switch (message->messageId) {
    case 1:
        initArgs = message->arg;
        window->inputFlagsWord = 0;
        window->nameEntryMode = initArgs->nameEntryMode;
        window->gridLayout = 4;
        window->gridVariant = 0;
        window->focusedRow = -1;
        window->focusedColumn = -1;
        window->parentWindow = initArgs->parentWindow;
        if (window != 0) UiElements_SetTextBufferSlotBlockCount(&window->header.object.elementStorage, 2);
        layoutRect = BuildKeyboardWindowLayout(window, initArgs->layoutResource);
        UiObj_SetRect(window, layoutRect->originX, layoutRect->originY, layoutRect->width, layoutRect->height);
        window->keyboardList = (UiList *)((UiChildListElement *)UiElement_FindById(&window->header.object.elementStorage, 0))->childList;
        UiList_SetItemDrawCallback(window->keyboardList, NameEntry_PrepareKeyboardCell);
        UiList_SetScrollAndSelection(window->keyboardList, 0, 0, 0);
        if (window->keyboardList != 0) window->keyboardList->actionSoundsSuppressed = 1;
        window->listOriginX = window->header.object.x + window->keyboardList->object.x;
        window->listOriginY = window->header.object.y + window->keyboardList->object.y;
        window->listEndX = window->listOriginX + window->keyboardList->object.widthBits;
        window->listEndY = window->listOriginY + window->keyboardList->object.heightBits;
        window->visibleRowCount = UiList_GetVisibleRowCount(window->keyboardList);
        window->visibleColumnCount = UiList_GetVisibleColumnCount(window->keyboardList);
        window->keyboardCellCount = window->keyboardList ? window->keyboardList->itemCount : 0;
        NameEntry_SetKeyboardGridLayout(window, initArgs->gridLayout);
        NameEntry_SetKeyboardGridVariant(window, initArgs->gridVariant);
        NameEntry_SetKeyboardFocus(window, initArgs->focusRow, initArgs->focusColumn);
        if (window != 0) window->inputBlocked = 1;
        transitions = gNameEntryKeyboardTransitions;
        UiObj_ConfigureTransitions(window, &transitions);
        UiObj_ShowTree(window);
        if (window->keyboardList->renderObject != 0) window->keyboardList->renderObject->renderDepthBase = 0x4a38;
        break;
    case 5:
        window->header.lifecycle.ready = 1;
        break;
    case 8:
        if (window->header.lifecycle.closeRequested) {
            UiObj_HideTree(window);
            window->header.lifecycle.closeRequested = 0;
        }
        break;
    case 13:
        switch ((s32)message->arg) {
        case 0x8000: {
            s32 columnCount = window->visibleColumnCount;
            s32 cellIndex = message->cellIndex;
            focusRow = cellIndex / columnCount;
            focusColumn = cellIndex % columnCount;
            NameEntry_SetKeyboardFocus(window, focusRow, focusColumn);
            if (!window->suppressNextNavigationSound) Sound_PlayMenuEffect(8);
            window->suppressNextNavigationSound = 0;
            outgoingMessage[0] = 0x13;
            outgoingMessage[1] = 0;
            outgoingMessage[2] = focusRow | (focusColumn << 16);
            UiObj_CallHandler(window->parentWindow, outgoingMessage);
            break;
        }
        case 0x8001: {
            s32 columnCount = window->visibleColumnCount;
            s32 cellIndex = message->cellIndex;
            focusRow = cellIndex / columnCount;
            focusColumn = cellIndex % columnCount;
            outgoingMessage[0] = 0x12;
            outgoingMessage[1] = focusRow | (focusColumn << 16);
            UiObj_CallHandler(window->parentWindow, outgoingMessage);
            break;
        }
        }
        break;
    case 6:
        window->header.lifecycle.closed = 1;
        if (window->header.lifecycle.destroyWhenClosed) UiObj_Destroy(window);
        break;
    default:
        return Stub_ReturnZero(window, 0);
    }
    return 0;
}
#pragma pop

extern void *UiObj_Create(u32, u32, void *, void *);

void *NameEntry_CreateKeyboardWindow(u8 nameEntryMode, u8 gridLayout, u8 gridVariant, s32 initialFocusRow, s32 initialFocusColumn, void *layoutResource, NameEntryWindow *parentWindow)
{
    struct {
        NameEntryKeyboardInitArgs args;
        UiObjectMessageTemplate message;
    } keyboardCreationStorage;
    keyboardCreationStorage.args.nameEntryMode = nameEntryMode;
    keyboardCreationStorage.args.gridLayout = gridLayout;
    keyboardCreationStorage.args.gridVariant = gridVariant;
    keyboardCreationStorage.args.focusRow = initialFocusRow;
    keyboardCreationStorage.args.focusColumn = initialFocusColumn;
    keyboardCreationStorage.args.layoutResource = layoutResource;
    keyboardCreationStorage.args.parentWindow = parentWindow;
    keyboardCreationStorage.message.argument0 = (u32)&keyboardCreationStorage.args;
    return UiObj_Create(0, sizeof(NameEntryKeyboardWindow), NameEntry_HandleKeyboardWindowMessage, &keyboardCreationStorage.message);
}

void NameEntry_GetKeyboardGridDimensions(NameEntryKeyboardWindow *keyboard, u32 *outRows, u32 *outColumns)
{
    if (outRows != 0) *outRows = keyboard->visibleRowCount;
    if (outColumns != 0) *outColumns = keyboard->visibleColumnCount;
}

u16 NameEntry_GetKeyboardMessageId(NameEntryKeyboardWindow *keyboard, s32 row, s32 column)
{
    s32 cellIndex;
    if (row < 0 || row >= keyboard->visibleRowCount) return 0xffff;
    if (column < 0 || column >= keyboard->visibleColumnCount) return 0xffff;
    cellIndex = keyboard->visibleColumnCount * row + column;
    return cellIndex + gNameEntryFirstKeyboardLayoutMessageBases[keyboard->gridLayout].variantMessageBases[keyboard->gridVariant];
}
