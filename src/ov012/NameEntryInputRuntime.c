#include "pad.h"
#include "name_entry_input_presets.h"
#include "save_data.h"
#include "ui_object_message_template.h"
extern void *UiElement_FindById(void *elementStorage, u32 elementId);
extern void *UiElements_BuildFromLayout(void *elementStorage, void *layoutResource, u32 layoutId, void *parentObject);
extern void UiObj_SetRect(void *window, s32 x, s32 y, u32 width, u32 height);
extern void UiObj_ConfigureTransitions(void *window, void *transitions);
extern void UiObj_ShowTree(void *window);
extern void UiObj_HideTree(void *window);
extern void UiObj_Destroy(void *window);
extern s32 Stub_ReturnZero(void *window, u32 messageId);
extern void *UiObj_Create(u32 existingObjectAddress, u32 byteCount, void *messageHandler, void *arguments);

#pragma push
typedef struct { u16 h[10]; } NameEntryActionHiddenElementView;

extern NameEntryActionHiddenElementView gNameEntryFirstActionHiddenElementId[];
extern void UiElement_SetVisibleWithChildren(u8 *, u32);

#pragma opt_strength_reduction off
void NameEntry_UpdateActionVisuals(NameEntryActionWindow *actions)
{
    s32 actionIndex;
    UiElement_SetVisibleWithChildren(UiElement_FindById(&actions->header.object.elementStorage, 0), 0);
    actionIndex = 0;
    goto cond;
body:
    {
        u16 *visualElementIds;
        UiElement *visibleElement;
        UiElement_SetVisibleWithChildren(UiElement_FindById(&actions->header.object.elementStorage, gNameEntryFirstActionHiddenElementId[actionIndex].h[0]), 0);
        if (actions->visualVariant < gNameEntryFirstActionVisualVariantCount[actionIndex].visualVariantCount) {
            visualElementIds = gNameEntryFirstActionVisualVariantCount[actionIndex].visualVariants[actions->visualVariant].elementIds;
        } else {
            visualElementIds = ((NameEntryActionPreset *)((u8 *)gNameEntryFirstActionVisualVariantCount + actionIndex * 0x14))->visualVariants[gNameEntryFirstActionVisualVariantCount[actionIndex].visualVariantCount - 1].elementIds;
        }
        if (actions->alternateVisualMask & (1 << actionIndex)) visualElementIds += 2;
        visibleElement = UiElement_FindById(&actions->header.object.elementStorage, (!actions->inputBlocked && actionIndex == actions->focusedActionIndex) ? visualElementIds[1] : visualElementIds[0]);
        visibleElement->flagsWord |= UI_ELEMENT_FLAG_VISIBLE;
        actionIndex++;
    }
cond:
    if (actionIndex < NAME_ENTRY_ACTION_COUNT) goto body;
}
#pragma opt_strength_reduction reset
#pragma pop

void NameEntry_SetActionVisualVariant(NameEntryActionWindow *actions, u32 visualVariant)
{
    if (visualVariant >= 2) return;
    if (visualVariant == actions->visualVariant) return;
    actions->visualVariant = visualVariant;
    NameEntry_UpdateActionVisuals(actions);
}

void NameEntry_SetActionFocus(NameEntryActionWindow *actions, s32 actionIndex)
{
    if (actionIndex >= NAME_ENTRY_ACTION_COUNT) return;
    actions->focusedActionIndex = actionIndex;
    NameEntry_UpdateActionVisuals(actions);
}



void NameEntry_SetActionInputBlocked(NameEntryActionWindow *actions, u32 blocked)
{
    if (actions != 0) actions->inputBlocked = blocked;
    NameEntry_UpdateActionVisuals(actions);
}

void NameEntry_SetActionAlternateVisual(NameEntryActionWindow *actions, u32 actionIndex, s32 useAlternateVisual)
{
    if (actions == 0) return;
    if (useAlternateVisual != 0) {
        actions->alternateVisualMask |= 1 << actionIndex;
    } else {
        actions->alternateVisualMask &= ~(1 << actionIndex);
    }
    NameEntry_UpdateActionVisuals(actions);
}




extern s32 UiObj_CallHandler(void *, s32 *);
extern void Sound_PlayMenuEffect(u32);

void NameEntry_ProcessActionPadInput(NameEntryActionWindow *actions)
{
    s32 message[3];
    u32 pressedKeys = Pad_GetPressed();
    u32 repeatKeys = Pad_GetRepeat();
    s32 newFocusIndex = -1;
    if (actions->inputBlocked) return;
    if (actions->focusedActionIndex == -1) return;
    if (pressedKeys & 1) {
        switch (actions->focusedActionIndex) {
        case 0:
            message[0] = 0x12;
            message[1] = newFocusIndex - 0xf0000000;
            UiObj_CallHandler(actions->parentWindow, message);
            break;
        case 1:
            message[0] = 0x12;
            message[1] = 0x10000000;
            UiObj_CallHandler(actions->parentWindow, message);
            break;
        }
    } else if (repeatKeys & 0x20) {
        message[0] = 0x14;
        message[1] = 0x20002;
        message[2] = actions->focusedActionIndex;
        if (UiObj_CallHandler(actions->parentWindow, message) != 0) return;
    } else if (pressedKeys & 0x10) {
        message[0] = 0x14;
        message[1] = 0x30002;
        message[2] = actions->focusedActionIndex;
        if (UiObj_CallHandler(actions->parentWindow, message) != 0) return;
    } else if (repeatKeys & 0x40) {
        if (actions->focusedActionIndex == 0) {
            message[0] = 0x14;
            message[1] = 2;
            message[2] = actions->focusedActionIndex;
            if (UiObj_CallHandler(actions->parentWindow, message) != 0) return;
        } else {
            newFocusIndex = actions->focusedActionIndex - 1;
        }
    } else if (repeatKeys & 0x80) {
        if (actions->focusedActionIndex == 1) {
            if (pressedKeys & 0x80) {
                message[0] = 0x14;
                message[1] = 0x10002;
                message[2] = actions->focusedActionIndex;
                if (UiObj_CallHandler(actions->parentWindow, message) != 0) return;
            }
        } else {
            newFocusIndex = actions->focusedActionIndex + 1;
        }
    }
    if (newFocusIndex == -1) return;
    NameEntry_SetActionFocus(actions, newFocusIndex);
    message[0] = 0x13;
    message[2] = newFocusIndex;
    message[1] = 2;
    UiObj_CallHandler(actions->parentWindow, message);
    Sound_PlayMenuEffect(8);
}

#pragma push
typedef struct { u16 h[10]; } NameEntryActionHitElementIds;
typedef struct { s32 x0, y0, x1, y1; } NameEntryActionHitRect;

extern NameEntryActionHitElementIds gNameEntryFirstActionVisualElementIds[];
extern void HitRects_Add(void *, NameEntryActionHitRect *, u32);

#pragma opt_strength_reduction off
void NameEntry_AddActionHitRects(NameEntryActionWindow *actions)
{
    NameEntryActionHitRect hitRect;
    NameEntryWindow *parentWindow = actions->parentWindow;
    s32 actionIndex = 0;
    goto cond;
body:
    {
        UiElement *element = UiElement_FindById(&actions->header.object.elementStorage, gNameEntryFirstActionVisualElementIds[actionIndex].h[0]);
        hitRect.x0 = actions->header.object.x + element->x;
        hitRect.y0 = actions->header.object.y + element->y;
        hitRect.x1 = hitRect.x0 + element->widthBits;
        hitRect.y1 = hitRect.y0 + element->heightBits;
        HitRects_Add(parentWindow->hitRects, &hitRect, 4);
        actionIndex++;
    }
cond:
    if (actionIndex < NAME_ENTRY_ACTION_COUNT) goto body;
}
#pragma opt_strength_reduction reset
#pragma pop

typedef struct NameEntryActionMessage {
    s32 id;
    NameEntryActionInitArgs *arg;
} NameEntryActionMessage;




static inline UiLayoutHeader *BuildActionWindowLayout(NameEntryActionWindow *window, void *layoutResource) {
    if (window == 0) return 0;
    return UiElements_BuildFromLayout(&window->header.object.elementStorage, layoutResource, 0xe, window);
}

s32 NameEntry_HandleActionWindowMessage(NameEntryActionWindow *window, NameEntryActionMessage *message)
{
    NameEntryActionInitArgs *initArgs;
    UiLayoutHeader *layoutRect;
    UiTransitionPreset transitions;

    switch (message->id) {
    case 1:
        initArgs = message->arg;
        window->inputFlagsWord = 0;
        window->nameEntryMode = initArgs->nameEntryMode;
        window->visualVariant = 3;
        window->parentWindow = initArgs->parentWindow;
        window->alternateVisualMask = 0;
        layoutRect = BuildActionWindowLayout(window, initArgs->layoutResource);
        UiObj_SetRect(window, layoutRect->originX, layoutRect->originY, layoutRect->width, layoutRect->height);
        NameEntry_AddActionHitRects(window);
        NameEntry_SetActionVisualVariant(window, initArgs->visualVariant);
        NameEntry_SetActionFocus(window, initArgs->focusedActionIndex);
        NameEntry_SetActionInputBlocked(window, 1);
        transitions = gNameEntryActionTransitions;
        UiObj_ConfigureTransitions(window, &transitions);
        UiObj_ShowTree(window);
        if (window != 0) window->header.object.renderDepthBase = 0x4e20;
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
    case 6:
        window->header.lifecycle.closed = 1;
        if (window->header.lifecycle.destroyWhenClosed) UiObj_Destroy(window);
        break;
    default:
        return Stub_ReturnZero(window, 0);
    }
    return 0;
}

void *NameEntry_CreateActionWindow(u8 nameEntryMode, u8 visualVariant, s32 focusedActionIndex, void *layoutResource, NameEntryWindow *parentWindow)
{
    struct {
        NameEntryActionInitArgs args;
        UiObjectMessageTemplate message;
    } constructorArguments;
    constructorArguments.args.nameEntryMode = nameEntryMode;
    constructorArguments.args.visualVariant = visualVariant;
    constructorArguments.args.focusedActionIndex = focusedActionIndex;
    constructorArguments.args.layoutResource = layoutResource;
    constructorArguments.args.parentWindow = parentWindow;
    constructorArguments.message.argument0 = (u32)&constructorArguments.args;
    return UiObj_Create(0, sizeof(NameEntryActionWindow), NameEntry_HandleActionWindowMessage, &constructorArguments.message);
}

extern void UiText_SetString(UiTextElement *, void *, u32);

s32 NameEntry_PrepareTextSlotRow(NameEntryTextSlotsWindow *textSlots, void *rowElements, s32 unused, s32 slotIndex)
{
    u32 cursorIndicatorVisible;
    void *slotText;
    UiTextElement *textElement;
    cursorIndicatorVisible = 0;
    if (!textSlots->inputBlocked && slotIndex == textSlots->textCursorIndex) cursorIndicatorVisible = 1;
    ((UiTextElement *)UiElement_FindById(rowElements, 1))->header.visible = cursorIndicatorVisible;
    if (textSlots->focusedSlotIndex != textSlots->textCursorIndex) cursorIndicatorVisible = 0;
    ((UiTextElement *)UiElement_FindById(rowElements, 2))->header.visible = cursorIndicatorVisible;
    textElement = UiElement_FindById(rowElements, 0);
    if (slotIndex < textSlots->textSlotCount) {
        slotText = &textSlots->textSlots[slotIndex];
    } else {
        slotText = 0;
    }
    if (textSlots->slotTextRefreshPending) {
        UiText_SetString(textElement, slotText, 0);
        if (slotIndex == textSlots->listSlotCount - 1) textSlots->slotTextRefreshPending = 0;
    } else {
        textElement->text = (s32)slotText;
        textElement->unk_1c = 0;
    }
    return 1;
}

void NameEntry_SetTextSlotFocus(NameEntryTextSlotsWindow *textSlots, s32 slotIndex)
{
    if (slotIndex >= textSlots->listSlotCount) return;
    textSlots->focusedSlotIndex = slotIndex;
    if (slotIndex >= 0) textSlots->textCursorIndex = slotIndex;
}

extern void Text_Copy(void *, void *);
extern void UiElements_ClearTextUploadMarks(void *);

void NameEntry_WriteCharacter(NameEntryTextSlotsWindow *textSlotsWindow, void *characterText)
{
    UiObj *rowWindow;
    Text_Copy(&textSlotsWindow->textSlots[textSlotsWindow->textCursorIndex], characterText);
    if (textSlotsWindow->textCursorIndex < textSlotsWindow->listSlotCount - 1) textSlotsWindow->textCursorIndex = textSlotsWindow->textCursorIndex + 1;
    if (textSlotsWindow->focusedSlotIndex != -1) textSlotsWindow->focusedSlotIndex = textSlotsWindow->textCursorIndex;
    textSlotsWindow->inputFlagsWord |= 2;
    if (textSlotsWindow->textSlotList != 0 && (rowWindow = textSlotsWindow->textSlotList->renderObject) != 0) UiElements_ClearTextUploadMarks(&rowWindow->elementStorage);
}

extern void Msg_GetString(u32, s32 *, s32 *);

void NameEntry_WriteMessageCharacter(NameEntryTextSlotsWindow *textSlotsWindow, u32 messageId)
{
    s32 messageStringAddress, b;
    Msg_GetString(messageId, &messageStringAddress, &b);
    NameEntry_WriteCharacter(textSlotsWindow, (void *)messageStringAddress);
}

#pragma push
extern s32 NameEntry_IsBlankSlotCode(u32);

#pragma opt_strength_reduction off
void NameEntry_DeleteCharacter(NameEntryTextSlotsWindow *textSlotsWindow)
{
    UiObj *rowWindow;
    s32 i;
    s32 lastSlotIndex;
    s32 moveCursorBack = 1;
    if (textSlotsWindow->textCursorIndex == 0) {
        moveCursorBack = 0;
    } else if (textSlotsWindow->textCursorIndex == textSlotsWindow->listSlotCount - 1) {
        if (NameEntry_IsBlankSlotCode(*(u8 *)&textSlotsWindow->textSlots[textSlotsWindow->listSlotCount - 1]) == 0) moveCursorBack = 0;
    }
    if (moveCursorBack != 0) textSlotsWindow->textCursorIndex = textSlotsWindow->textCursorIndex - 1;
    if (textSlotsWindow->focusedSlotIndex != -1) textSlotsWindow->focusedSlotIndex = textSlotsWindow->textCursorIndex;
    Text_Copy(&textSlotsWindow->textSlots[textSlotsWindow->textCursorIndex], textSlotsWindow->blankSlotText);
    i = textSlotsWindow->textCursorIndex;
    goto cond;
body:
    Text_Copy(&textSlotsWindow->textSlots[i], &textSlotsWindow->textSlots[i + 1]);
    i++;
cond:
    lastSlotIndex = textSlotsWindow->listSlotCount - 1;
    if (i < lastSlotIndex) goto body;
    Text_Copy(&textSlotsWindow->textSlots[lastSlotIndex], textSlotsWindow->blankSlotText);
    textSlotsWindow->inputFlagsWord |= 2;
    if (textSlotsWindow->textSlotList != 0 && (rowWindow = textSlotsWindow->textSlotList->renderObject) != 0) UiElements_ClearTextUploadMarks(&rowWindow->elementStorage);
}
#pragma pop

u32 NameEntry_GetTextSlotCount(NameEntryTextSlotsWindow *textSlots)
{
    return textSlots->textSlotCount;
}

u32 NameEntry_GetTextCursorIndex(NameEntryTextSlotsWindow *textSlots)
{
    return textSlots->textCursorIndex;
}

#pragma push
#pragma opt_strength_reduction off


s32 NameEntry_HasNonBlankSlot(NameEntryTextSlotsWindow *textSlots)
{
    s32 i = 0;
    goto cond;
body:
    if (NameEntry_IsBlankSlotCode(*(u8 *)&textSlots->textSlots[i]) == 0) return 1;
    i++;
cond:
    if (i < textSlots->textSlotCount) goto body;
    return 0;
}
#pragma pop

#pragma push
extern SaveMetadata *SaveData_GetMetadata(void);
extern void Text_Concat(u8 *, u8 *, u8 *);

#pragma opt_strength_reduction off
void NameEntry_CommitText(NameEntryTextSlotsWindow *textSlotsWindow)
{
    u8 *savedText;
    s32 i;
    s32 j;
    if (textSlotsWindow->textSlotCount == 0) return;
    switch (textSlotsWindow->nameEntryMode) {
    case 0:
        savedText = SaveData_GetMetadata()->nameEntryModeZeroText;
        break;
    case 1:
        savedText = SaveData_GetMetadata()->nameEntryModeOneText;
        break;
    }
    i = 0;
    goto c1;
b1:
    if (NameEntry_IsBlankSlotCode(*(u8 *)&textSlotsWindow->textSlots[i]) == 0) goto d1;
    i++;
c1:
    if (i < textSlotsWindow->textSlotCount) goto b1;
d1:
    j = textSlotsWindow->textSlotCount - 1;
    goto c2;
b2:
    if (NameEntry_IsBlankSlotCode(*(u8 *)&textSlotsWindow->textSlots[j]) == 0) goto d2;
    j--;
c2:
    if (j >= 0) goto b2;
d2:
    if (i > j) return;
    *savedText = 0;
    goto c3;
b3:
    Text_Concat(savedText, savedText, (u8 *)&textSlotsWindow->textSlots[i]);
    i++;
c3:
    if (i <= j) goto b3;
}
#pragma pop




void NameEntry_UpdateTextSlotSelection(NameEntryTextSlotsWindow *textSlotsWindow, s32 slotIndex)
{
    s32 message[3];
    u32 pressedKeys = Pad_GetPressed();
    u32 repeatKeys = Pad_GetRepeat();
    s32 inputCommand = -1;
    if (textSlotsWindow->inputBlocked) return;
    if (slotIndex != -1) {
        textSlotsWindow->textCursorIndex = slotIndex;
        inputCommand = 0x10000006;
    } else {
        if (textSlotsWindow->focusedSlotIndex == -1) return;
        if (repeatKeys & 0x40) {
            message[0] = 0x14;
            message[1] = 3;
            message[2] = textSlotsWindow->focusedSlotIndex;
            if (UiObj_CallHandler(textSlotsWindow->parentWindow, message) != 0) return;
        } else if (pressedKeys & 0x80) {
            message[0] = 0x14;
            message[1] = 0x10003;
            message[2] = textSlotsWindow->focusedSlotIndex;
            if (UiObj_CallHandler(textSlotsWindow->parentWindow, message) != 0) return;
        } else if (repeatKeys & 0x20) {
            if (textSlotsWindow->textCursorIndex == 0) {
                if (pressedKeys & 0x20) {
                    textSlotsWindow->textCursorIndex = textSlotsWindow->listSlotCount - 1;
                    inputCommand = 0x10000003;
                }
            } else {
                textSlotsWindow->textCursorIndex = textSlotsWindow->textCursorIndex - 1;
                inputCommand = 0x10000003;
            }
        } else if (repeatKeys & 0x10) {
            if (textSlotsWindow->textCursorIndex == textSlotsWindow->listSlotCount - 1) {
                if (pressedKeys & 0x10) {
                    textSlotsWindow->textCursorIndex = 0;
                    inputCommand = 0x10000004;
                }
            } else {
                textSlotsWindow->textCursorIndex = textSlotsWindow->textCursorIndex + 1;
                inputCommand = 0x10000004;
            }
        }
    }
    if (inputCommand == -1) return;
    textSlotsWindow->focusedSlotIndex = textSlotsWindow->textCursorIndex;
    message[1] = inputCommand;
    message[0] = 0x12;
    UiObj_CallHandler(textSlotsWindow->parentWindow, message);
    message[0] = 0x13;
    message[1] = 3;
    message[2] = textSlotsWindow->focusedSlotIndex;
    UiObj_CallHandler(textSlotsWindow->parentWindow, message);
    Sound_PlayMenuEffect(8);
}

#pragma push
#pragma opt_lifetimes off

typedef struct NameEntryTextSlotsMessageView {
    s32 messageId;
    NameEntryTextSlotsInitArgs *arg;
} NameEntryTextSlotsMessageView;



extern void UiElements_SetTextBufferSlotBlockCount(void *, u32);
extern void UiList_ConfigureGrid(UiList *, u32, u32, u32);
extern void UiList_SetItemDrawCallback(UiList *, void *);
extern void UiList_AddGridHitRects(UiList *, void *, u32, u32);

static inline UiLayoutHeader *BuildTextSlotsWindowLayout(NameEntryTextSlotsWindow *window, void *layoutResource) {
    if (window == 0) return 0;
    return UiElements_BuildFromLayout(&window->header.object.elementStorage, layoutResource, 0xf, window);
}

#pragma opt_strength_reduction off
s32 NameEntry_HandleTextSlotsMessage(NameEntryTextSlotsWindow *window, NameEntryTextSlotsMessageView *message)
{
    NameEntryTextSlotsInitArgs *initArgs;
    UiLayoutHeader *layoutRect;
    UiTransitionPreset transitions;
    u8 *savedText;
    s32 slotIndex;
    struct { u8 c; u8 z; } characterText;

    switch (message->messageId) {
    case 1:
        initArgs = message->arg;
        window->nameEntryMode = initArgs->nameEntryMode;
        window->parentWindow = initArgs->parentWindow;
        window->textSlotCount = 0;
        window->textCursorIndex = 0;
        window->inputFlagsWord = 0;
        switch (window->nameEntryMode) {
        case 0:
            window->listSlotCount = NAME_ENTRY_TEXT_SLOT_COUNT;
            savedText = SaveData_GetMetadata()->nameEntryModeZeroText;
            break;
        case 1:
            window->listSlotCount = NAME_ENTRY_TEXT_SLOT_COUNT;
            savedText = SaveData_GetMetadata()->nameEntryModeOneText;
            break;
        }
        if (window != 0) UiElements_SetTextBufferSlotBlockCount(&window->header.object.elementStorage, 2);
        layoutRect = BuildTextSlotsWindowLayout(window, initArgs->layoutResource);
        UiObj_SetRect(window, layoutRect->originX, layoutRect->originY, layoutRect->width, layoutRect->height);
        window->textSlotList = ((UiChildListElement *)UiElement_FindById(&window->header.object.elementStorage, 0xc))->childList;
        UiList_ConfigureGrid(window->textSlotList, window->listSlotCount, window->listSlotCount, 0);
        UiList_SetItemDrawCallback(window->textSlotList, NameEntry_PrepareTextSlotRow);
        UiList_AddGridHitRects(window->textSlotList, window->parentWindow->hitRects, 1, 4);
        slotIndex = 0;
        window->header.lifecycleWord = 0;
        window->blankSlotText[0] = 1;
        window->blankSlotText[1] = 0;
        goto c1;
b1:
        Text_Copy(&window->textSlots[slotIndex], window->blankSlotText);
        slotIndex++;
c1:
        if (slotIndex < window->listSlotCount) goto b1;
        window->textSlotCount = window->listSlotCount;
        slotIndex = 0;
        characterText.z = 0;
        goto c2;
b2:
        if (*savedText == 0) goto d2;
        characterText.c = *savedText;
        NameEntry_WriteCharacter(window, &characterText);
        slotIndex++;
        savedText++;
c2:
        if (slotIndex < window->listSlotCount) goto b2;
d2:
        if (window != 0) window->inputBlocked = 1;
        transitions = gNameEntryTextSlotsTransitionPreset;
        UiObj_ConfigureTransitions(window, &transitions);
        UiObj_ShowTree(window);
        if (window != 0) window->header.object.renderDepthBase = 0x4650;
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

void *NameEntry_CreateTextSlotsWindow(u8 nameEntryMode, void *layoutResource, NameEntryWindow *parentWindow)
{
    struct {
        NameEntryTextSlotsInitArgs args;
        UiObjectMessageTemplate message;
    } constructorArguments;
    constructorArguments.args.nameEntryMode = nameEntryMode;
    constructorArguments.args.layoutResource = layoutResource;
    constructorArguments.args.parentWindow = parentWindow;
    constructorArguments.message.argument0 = (u32)&constructorArguments.args;
    return UiObj_Create(0, sizeof(NameEntryTextSlotsWindow), NameEntry_HandleTextSlotsMessage, &constructorArguments.message);
}



void NameEntry_SetInputBlocked(NameEntryWindow *window, u32 blocked)
{
    if (window->keyboard != 0) {
        window->keyboard->inputBlocked = blocked;
    }
    if (window->layoutSelector != 0) {
        window->layoutSelector->inputBlocked = blocked;
    }
    if (window->actions != 0) {
        NameEntry_SetActionInputBlocked(window->actions, blocked);
    }
    if (window->textSlots != 0) {
        window->textSlots->inputBlocked = blocked;
    }
}


extern void NameEntry_SetKeyboardGridVariant(NameEntryKeyboardWindow *, u32);

void NameEntry_SetKeyboardVariant(NameEntryWindow *window, u8 variant)
{
    UiObj *rowWindow;
    if (window->keyboardVariant == (u8)variant) return;
    if (window->keyboard != 0) {
        NameEntry_SetKeyboardGridVariant(window->keyboard, variant);
        if (window->keyboard->keyboardList != 0 && (rowWindow = window->keyboard->keyboardList->renderObject) != 0) {
            UiElements_ClearTextUploadMarks(&rowWindow->elementStorage);
        }
    }
    if (window->actions != 0) {
        NameEntry_SetActionVisualVariant(window->actions, variant);
    }
    Sound_PlayMenuEffect(1);
    window->keyboardVariant = variant;
}

#pragma push
#pragma opt_propagation off

extern void NameEntry_SetKeyboardGridLayout(NameEntryKeyboardWindow *, u32);
extern void NameEntry_SetLayoutSelectorSelection(NameEntryLayoutSelectorWindow *, u32);

void NameEntry_SetKeyboardLayout(NameEntryWindow *window, u8 layout)
{
    NameEntryWindow *windowState = window;
    UiObj *rowWindow;
    u8 variantLimit;
    if (windowState->keyboardLayout == layout) return;
    Sound_PlayMenuEffect(9);
    if (windowState->keyboard != 0) {
        NameEntry_SetKeyboardGridLayout(windowState->keyboard, layout);
        if (windowState->keyboard->keyboardList != 0 && (rowWindow = windowState->keyboard->keyboardList->renderObject) != 0) {
            UiElements_ClearTextUploadMarks(&rowWindow->elementStorage);
        }
    }
    if (windowState->layoutSelector != 0) {
        NameEntry_SetLayoutSelectorSelection(windowState->layoutSelector, layout);
    }
    windowState->keyboardLayout = layout;
    variantLimit = (windowState->keyboardLayout >= 3) ? 0 : gNameEntryFirstKeyboardLayoutVariantLimit[windowState->keyboardLayout].variantLimit;
    if (windowState->keyboardVariant >= (u8)variantLimit) {
        NameEntry_SetKeyboardVariant(windowState, 0);
    }
}
#pragma pop

typedef struct {
    u32 sizeMode;
    u32 verticalAnchorMode;
    u32 transitionMode;
    u32 frameStyle;
    u16 xPlacementOperand;
    u16 yPlacementOperand;
    u32 f14;
    u32 titleSelector;
    u32 revealDelayMode;
    u32 a20 : 1;
    u32 b20 : 2;
    u32 c20 : 1;
    u16 messageId;
    u16 pad26;
    void *callbackHostAddress;
    u32 f2c;
    u32 choiceCallbacksEnabled : 1;
} NameEntryCommitMessageRequest;
struct UiRequestOpenStatePrefixView;
extern void MI_CpuFill8(void *, u32, u32);
extern void *UiWindow_CreateMessageRequest(u32 requestCreationData);
extern void UiWindow_OpenRequest(struct UiRequestOpenStatePrefixView *request);

void NameEntry_BeginCommitMessage(NameEntryWindow *window)
{
    NameEntryCommitMessageRequest messageRequest;
    MI_CpuFill8(&messageRequest, 0, 0x34);
    messageRequest.callbackHostAddress = window;
    switch (window->nameEntryMode) {
    case 0:
        messageRequest.messageId = 0x90c2;
        break;
    case 1:
        messageRequest.messageId = 0x90c3;
        break;
    }
    messageRequest.choiceCallbacksEnabled = 1;
    MI_CpuFill8(&messageRequest, 0, 0x24);
    messageRequest.sizeMode = 1;
    messageRequest.frameStyle = 0;
    messageRequest.titleSelector = 0;
    messageRequest.revealDelayMode = 1;
    messageRequest.xPlacementOperand = 0x7fff;
    messageRequest.yPlacementOperand = 0x7fff;
    messageRequest.verticalAnchorMode = 0;
    messageRequest.transitionMode = 1;
    messageRequest.sizeMode = 1;
    messageRequest.c20 = 1;
    messageRequest.a20 = 1;
    window->pendingMessageRequest = UiWindow_CreateMessageRequest((u32)&messageRequest);
    UiWindow_OpenRequest((struct UiRequestOpenStatePrefixView *)window->pendingMessageRequest);
    window->pendingMessageResult = 0;
    NameEntry_SetInputBlocked(window, 1);
    window->lifecycleState = NAME_ENTRY_STATE_COMMIT_MESSAGE;
}



void NameEntry_RefreshActionAvailability(NameEntryWindow *window)
{
    if (NameEntry_GetTextSlotCount(window->textSlots) == 0) window->hasTextSlots = 0; else window->hasTextSlots = 1;
    NameEntry_SetActionAlternateVisual(window->actions, 0, !window->hasTextSlots);
    if (NameEntry_HasNonBlankSlot(window->textSlots) != 0) window->hasNonBlankSlot = 1; else window->hasNonBlankSlot = 0;
    NameEntry_SetActionAlternateVisual(window->actions, 1, !window->hasNonBlankSlot);
}



void NameEntry_TryDeleteCharacter(NameEntryWindow *window)
{
    if (window->textSlots == 0) return;
    if (window->hasTextSlots == 0) {
        Sound_PlayMenuEffect(10);
        return;
    }
    Sound_PlayMenuEffect(4);
    NameEntry_DeleteCharacter(window->textSlots);
    NameEntry_RefreshActionAvailability(window);
}



void NameEntry_TryCommitText(NameEntryWindow *window)
{
    if (window->hasNonBlankSlot == 0) {
        Sound_PlayMenuEffect(10);
        return;
    }
    Sound_PlayMenuEffect(1);
    NameEntry_CommitText(window->textSlots);
    NameEntry_BeginCommitMessage(window);
}


extern u32 NameEntry_GetKeyboardMessageId(NameEntryKeyboardWindow *, u16, u16);

void NameEntry_DispatchInputCommand(NameEntryWindow *window, s32 command)
{
    u32 messageId;
    switch (command) {
    case 0x0fffffff:
        NameEntry_TryDeleteCharacter(window);
        return;
    case 0x10000000:
        NameEntry_TryCommitText(window);
        return;
    case 0x10000001:
        NameEntry_SetKeyboardLayout(window, (u8)(window->keyboardLayout == 0 ? 2 : window->keyboardLayout - 1));
        return;
    case 0x10000002:
        NameEntry_SetKeyboardLayout(window, (u8)(window->keyboardLayout == 2 ? 0 : window->keyboardLayout + 1));
        return;
    default:
        messageId = NameEntry_GetKeyboardMessageId(window->keyboard, (u16)command, (u16)(command >> 16));
        if (messageId == 0xffff) return;
        Sound_PlayMenuEffect(1);
        NameEntry_WriteMessageCharacter(window->textSlots, messageId);
        NameEntry_RefreshActionAvailability(window);
        return;
    }
}

void NameEntry_HandleLayoutSelectionRequest(NameEntryWindow *window, s32 msg, u32 requestedLayout)
{
    if (msg != 0x10000005) return;
    if (requestedLayout == window->keyboardLayout) return;
    NameEntry_SetKeyboardLayout(window, (u8)requestedLayout);
}


extern void NameEntry_SetKeyboardFocus(NameEntryKeyboardWindow *, u32, u32);
extern void NameEntry_SetLayoutSelectorFocus(NameEntryLayoutSelectorWindow *, s32);

void NameEntry_SetInputFocus(NameEntryWindow *window, u32 focusGroup, s32 focusValue)
{
    s32 keyboardRow = -1;
    s32 keyboardColumn = -1;
    s32 layoutFocus = -1;
    s32 actionFocus = -1;
    s32 textSlotFocus = -1;
    switch (focusGroup) {
    case 0:
        keyboardRow = (u16)focusValue;
        keyboardColumn = (u16)(focusValue >> 16);
        break;
    case 1:
        layoutFocus = focusValue;
        break;
    case 2:
        actionFocus = focusValue;
        break;
    case 3:
        textSlotFocus = focusValue;
        break;
    }
    NameEntry_SetKeyboardFocus(window->keyboard, keyboardRow, keyboardColumn);
    NameEntry_SetLayoutSelectorFocus(window->layoutSelector, layoutFocus);
    NameEntry_SetActionFocus(window->actions, actionFocus);
    NameEntry_SetTextSlotFocus(window->textSlots, textSlotFocus);
    window->inputFocusGroup = focusGroup;
}

#pragma push
extern void NameEntry_GetKeyboardGridDimensions(NameEntryKeyboardWindow *, s32 *, s32 *);

#pragma opt_strength_reduction off
u32 NameEntry_NavigateInputFocus(NameEntryWindow *window, u32 destinationGroup, u32 sourceGroup, u32 direction, s32 sourceFocus)
{
    NameEntryTextSlotKeyboardColumnMapStorage textSlotKeyboardColumnMap;
    s32 rowCount, columnCount;
    NameEntryActionFocusKeyboardRowMapStorage actionKeyboardRowMap;
    NameEntryLayoutFocusKeyboardColumnMapStorage layoutKeyboardColumnMap;
    s32 destinationFocus, keyboardRow, keyboardColumn;
    u8 *pa, *pb;

    /* Both focus lookup tables use the action table's address in the overlay. */
    actionKeyboardRowMap = ((const NameEntryInputPresetStorage *)gNameEntryFirstActionVisualVariantCount)->actionKeyboardRows;
    layoutKeyboardColumnMap = ((const NameEntryInputPresetStorage *)gNameEntryFirstActionVisualVariantCount)->layoutKeyboardColumns;
    textSlotKeyboardColumnMap = gNameEntryTextSlotFocusKeyboardColumns;
    if (destinationGroup == sourceGroup) return 0;
    NameEntry_GetKeyboardGridDimensions(window->keyboard, &rowCount, &columnCount);
    switch (destinationGroup) {
    case 0:
        if (sourceGroup == 2) {
            if (sourceFocus < 0 || sourceFocus >= 2) return 0;
            if (window->rememberedFocusGroup == 0) {
                keyboardRow = window->rememberedKeyboardRow;
                window->rememberedFocusGroup = 5;
            } else {
                keyboardRow = actionKeyboardRowMap.actionRowMappings[sourceFocus].preferredKeyboardRow;
                if (keyboardRow >= rowCount) keyboardRow = rowCount - 1;
            }
            switch (direction) {
            case 2:
                keyboardColumn = columnCount - 1;
                break;
            case 3:
                keyboardColumn = 0;
                break;
            default:
                return 0;
            }
        } else if (sourceGroup == 1) {
            if (sourceFocus < 0 || sourceFocus >= 3) return 0;
            if (window->rememberedFocusGroup == 0) {
                keyboardColumn = window->rememberedKeyboardColumn;
                window->rememberedFocusGroup = 5;
            } else {
                keyboardColumn = layoutKeyboardColumnMap.keyboardColumns[sourceFocus];
                if (keyboardColumn >= columnCount) keyboardColumn = columnCount - 1;
            }
            switch (direction) {
            case 0:
                keyboardRow = rowCount - 1;
                break;
            case 1:
                keyboardRow = 0;
                break;
            default:
                return 0;
            }
        } else if (sourceGroup == 3) {
            if (window->rememberedFocusGroup == 0) {
                keyboardColumn = window->rememberedKeyboardColumn;
                window->rememberedFocusGroup = 5;
            } else {
                keyboardColumn = textSlotKeyboardColumnMap.keyboardColumns[sourceFocus];
                if (keyboardColumn >= columnCount) keyboardColumn = columnCount - 1;
            }
            switch (direction) {
            case 0:
                keyboardRow = rowCount - 1;
                break;
            case 1:
                keyboardRow = 0;
                break;
            default:
                return 0;
            }
        }
        destinationFocus = keyboardRow | (keyboardColumn << 16);
        break;
    case 1:
        destinationFocus = window->keyboardLayout;
        switch (sourceGroup) {
        case 0:
            window->rememberedKeyboardRow = sourceFocus;
            window->rememberedKeyboardColumn = sourceFocus >> 16;
            window->rememberedFocusGroup = sourceGroup;
            break;
        case 2:
            window->rememberedFocus = sourceFocus;
            window->rememberedFocusGroup = sourceGroup;
            break;
        }
        break;
    case 2:
        switch (sourceGroup) {
        case 0:
            keyboardRow = (u16)sourceFocus;
            keyboardColumn = (u16)(sourceFocus >> 16);
            destinationFocus = -1;
            sourceFocus = 0;
            goto cond;
        body:
            if (keyboardRow >= actionKeyboardRowMap.actionRowMappings[sourceFocus].minimumKeyboardRow && keyboardRow <= ((NameEntryActionFocusKeyboardRowMapRecord *)&actionKeyboardRowMap.actionRowMappings[0].maximumKeyboardRow)[sourceFocus].minimumKeyboardRow) {
                destinationFocus = sourceFocus;
                goto done;
            }
            sourceFocus++;
        cond:
            if (sourceFocus < 2) goto body;
        done:
            if (destinationFocus == -1) return 0;
            window->rememberedFocusGroup = 0;
            window->rememberedKeyboardRow = keyboardRow & 0xff;
            window->rememberedKeyboardColumn = keyboardColumn & 0xff;
            break;
        case 1:
        case 3:
            switch (direction) {
            case 0:
                destinationFocus = 1;
                break;
            case 1:
                destinationFocus = 0;
                break;
            case 2:
            case 3:
                return 0;
            }
            window->rememberedFocusGroup = 5;
            break;
        }
        break;
    case 3:
        destinationFocus = NameEntry_GetTextCursorIndex(window->textSlots);
        switch (sourceGroup) {
        case 0:
            window->rememberedKeyboardRow = sourceFocus;
            window->rememberedKeyboardColumn = sourceFocus >> 16;
            window->rememberedFocusGroup = sourceGroup;
            break;
        case 2:
            window->rememberedFocus = sourceFocus;
            window->rememberedFocusGroup = sourceGroup;
            break;
        }
        break;
    default:
        return 0;
    }
    NameEntry_SetInputFocus(window, destinationGroup, destinationFocus);
    Sound_PlayMenuEffect(8);
    return 1;
}
#pragma opt_strength_reduction reset
#pragma pop
