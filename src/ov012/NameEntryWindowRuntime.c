#include "resource_load_descriptor.h"
#include "name_entry.h"

#pragma push
NameEntryWindow *gNameEntryWindow;
extern char gNameEntryResourceLoadName[];

const ResourceLoadDescriptor gNameEntryResourceLoadDescriptors[8] = {
    { 1, 255, { 0, 0 }, (u32)gNameEntryResourceLoadName },
    { 3, 5, { 0, 0 }, 9 },
    { 3, 5, { 0, 0 }, 37 },
    { 3, 5, { 0, 0 }, 19 },
    { 3, 5, { 0, 0 }, 20 },
    { 3, 5, { 0, 0 }, 21 },
    { 3, 5, { 0, 0 }, 22 },
    { 3, 5, { 0, 0 }, 23 },
};
extern u8 gNameEntryResourceLookupName[];

extern void Text_SelectFontPaletteOneWithWindowOverride(void);
extern void UiObj_SetRect(void *, s32, s32, u32, u32);
extern void UiObj_ShowTree(UiObj *treeCursor);
extern void *ResourceLoad_GetFilePayloadByKey(void *, void *);
extern void HitRects_Init(void *);
extern void *NameEntry_CreateLayout0Window(u32, void *);
extern void *NameEntry_CreateModeTextWindow(u32, void *);
extern void *NameEntry_CreateKeyboardWindow(u32, u32, u32, s32, s32, void *, void *);
extern void *NameEntry_CreateLayout10Window(u32, void *);
extern void *NameEntry_CreateLayoutSelectorWindow(u32, u32, s32, void *, void *);
extern void *NameEntry_CreateActionWindow(u32, u32, s32, void *, void *);
extern void *NameEntry_CreateTextSlotsWindow(u32, void *, void *);
extern void Sound_PlayMenuEffect(u32);
extern void HitRects_Register(void *);
extern void NameEntry_SetInputBlocked(NameEntryWindow *, u32);
extern void NameEntry_RefreshActionAvailability(NameEntryWindow *);
extern void NameEntry_SetInputFocus(NameEntryWindow *, u32, u32);
extern void HitRects_Unregister(void *);
extern NameEntryWindowHeader *NameEntry_PollChildDestruction(NameEntryWindowHeader *);
extern void UiObj_HideTree(NameEntryWindow *);
extern void NameEntry_PollPendingWindow(NameEntryWindow *);
extern void NameEntry_ProcessInput(NameEntryWindow *);
extern void NameEntry_DispatchInputCommand(NameEntryWindow *, u32);
extern s32 NameEntry_NavigateInputFocus(NameEntryWindow *, u32, u32, u32, u32);
extern void UiObj_Destroy(void *);
extern void ResourceLoad_RequestDestroy(void *);
extern void Text_SelectFontPaletteTwoAndClearWindowOverride(void);
extern void Text_SelectFontPaletteZeroAndClearWindowOverride(void);
extern s32 Stub_ReturnZero(NameEntryWindow *, u32);

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
s32 NameEntry_HandleWindowMessage(NameEntryWindow *window, u32 *message)
{
    s32 childIndex;
    void *emptyChildWindow;
    void *layoutResourcePayload;
    u32 destinationFocusGroup;
    switch (message[0]) {
    case 1:
        gNameEntryWindow = window;
        window->nameEntryMode = message[1];
        emptyChildWindow = childIndex = 0;
        goto c1;
    b1:
        window->childWindows[childIndex] = emptyChildWindow;
        childIndex++;
    c1:
        if (childIndex < NAME_ENTRY_CHILD_WINDOW_COUNT) goto b1;
        window->pendingMessageRequest = 0;
        window->childClosurePending = 0;
        window->lifecycleState = NAME_ENTRY_STATE_LOADING;
        window->keyboardLayout = 0;
        window->keyboardVariant = 0;
        window->inputFocusGroup = NAME_ENTRY_FOCUS_NONE;
        window->actionAvailabilityWord = 0;
        window->rememberedFocusGroup = NAME_ENTRY_FOCUS_NONE;
        window->resourceLoader = (void *)ResourceLoad_Start((u32)gNameEntryResourceLoadDescriptors, 8, (u32)window);
        Text_SelectFontPaletteOneWithWindowOverride();
        UiObj_SetRect(window, 0, 0, 0x100, 0xc0);
        break;
    case 7:
        UiObj_ShowTree(&window->header.object);
        break;
    case 3:
        window->lifecycleState = NAME_ENTRY_STATE_OPENING;
        layoutResourcePayload = ResourceLoad_GetFilePayloadByKey(window->resourceLoader, gNameEntryResourceLookupName);
        HitRects_Init(window->hitRects);
        window->childWindows[0] = NameEntry_CreateLayout0Window(window->nameEntryMode, layoutResourcePayload);
        window->childWindows[1] = NameEntry_CreateModeTextWindow(window->nameEntryMode, layoutResourcePayload);
        window->childWindows[2] = NameEntry_CreateKeyboardWindow(window->nameEntryMode, window->keyboardLayout, window->keyboardVariant, -1, -1, layoutResourcePayload, window);
        window->childWindows[3] = NameEntry_CreateLayout10Window(window->nameEntryMode, layoutResourcePayload);
        window->childWindows[4] = NameEntry_CreateLayoutSelectorWindow(window->nameEntryMode, window->keyboardLayout, -1, layoutResourcePayload, window);
        window->childWindows[5] = NameEntry_CreateActionWindow(window->nameEntryMode, window->keyboardVariant, -1, layoutResourcePayload, window);
        window->childWindows[6] = NameEntry_CreateTextSlotsWindow(window->nameEntryMode, layoutResourcePayload, window);
        if (window != 0) window->header.object.dispatchSuppressed = 0;
        Sound_PlayMenuEffect(12);
        break;
    case 8:
        if (window->header.lifecycle.ready == 0 && window->lifecycleState == NAME_ENTRY_STATE_OPENING) {
            s32 allChildrenReady = 1;
            childIndex = 0;
            goto c2;
        b2:
            {
                NameEntryWindowHeader *childWindow = window->childWindows[childIndex];
                s32 childReady = childWindow != 0 ? childWindow->lifecycle.ready : 1;
                if (childReady == 0) allChildrenReady = 0;
            }
            childIndex++;
        c2:
            if (childIndex < NAME_ENTRY_CHILD_WINDOW_COUNT) goto b2;
            window->header.lifecycle.ready = allChildrenReady;
            if (window->header.lifecycle.ready == 0) break;
            HitRects_Register(window->hitRects);
            NameEntry_SetInputBlocked(window, 0);
            NameEntry_RefreshActionAvailability(window);
            NameEntry_SetInputFocus(window, 0, 0);
            window->lifecycleState = NAME_ENTRY_STATE_INPUT;
        }
        if (window->header.lifecycle.closeRequested != 0) {
            HitRects_Unregister(window->hitRects);
            childIndex = 0;
            goto c3;
        b3:
            {
                NameEntryWindowHeader *closingChild = window->childWindows[childIndex];
                if (closingChild != 0 && closingChild->lifecycle.closing == 0 && closingChild->lifecycle.closed == 0) {
                    closingChild->lifecycle.ready = 0;
                    closingChild->lifecycle.closeRequested = 1;
                    closingChild->lifecycle.closing = 1;
                }
            }
            childIndex++;
        c3:
            if (childIndex < NAME_ENTRY_CHILD_WINDOW_COUNT) goto b3;
            window->header.lifecycle.closeRequested = 0;
            window->childClosurePending = 1;
        } else if (window->childClosurePending != 0) {
            childIndex = 0;
            goto c4;
        b4:
            {
                NameEntryWindowHeader *remainingChild = NameEntry_PollChildDestruction(window->childWindows[childIndex]);
                window->childWindows[childIndex] = remainingChild;
                if (remainingChild != 0) return 0;
            }
            childIndex++;
        c4:
            if (childIndex < NAME_ENTRY_CHILD_WINDOW_COUNT) goto b4;
            window->childClosurePending = 0;
            UiObj_HideTree(window);
        } else {
            NameEntry_PollPendingWindow(window);
        }
        break;
    case 12:
        if (window->header.lifecycle.ready != 0) NameEntry_ProcessInput(window);
        break;
    case 16:
        window->pendingMessageResult = message[1];
        break;
    case 17:
        window->pendingMessageResult = 1;
        break;
    case 18:
        NameEntry_DispatchInputCommand(window, message[1]);
        break;
    case 19:
        window->rememberedFocusGroup = NAME_ENTRY_FOCUS_NONE;
        break;
    case 20: {
        u32 sourceFocusGroup = (u8)(u16)message[1];
        u32 navigationDirection = (u8)(u16)((s32)message[1] >> 16);
        switch (sourceFocusGroup) {
        case 0:
            switch (navigationDirection) {
            case 0: destinationFocusGroup = 1; break;
            case 1: destinationFocusGroup = 3; break;
            case 2:
            case 3: destinationFocusGroup = 2; break;
            }
            break;
        case 1:
            switch (navigationDirection) {
            case 0: destinationFocusGroup = 3; break;
            case 1: destinationFocusGroup = (window->rememberedFocusGroup == NAME_ENTRY_FOCUS_ACTIONS) ? NAME_ENTRY_FOCUS_ACTIONS : NAME_ENTRY_FOCUS_KEYBOARD; break;
            }
            break;
        case 2:
            switch (navigationDirection) {
            case 0: destinationFocusGroup = 1; break;
            case 1: destinationFocusGroup = 3; break;
            case 2:
            case 3: destinationFocusGroup = 0; break;
            }
            break;
        case 3:
            switch (navigationDirection) {
            case 0: destinationFocusGroup = (window->rememberedFocusGroup == NAME_ENTRY_FOCUS_ACTIONS) ? NAME_ENTRY_FOCUS_ACTIONS : NAME_ENTRY_FOCUS_KEYBOARD; break;
            case 1: destinationFocusGroup = 1; break;
            }
            break;
        }
        return NameEntry_NavigateInputFocus(window, destinationFocusGroup, sourceFocusGroup, navigationDirection, message[2]);
    }
    case 4:
        if (window != 0) window->header.object.dispatchSuppressed = 1;
        break;
    case 6:
        window->header.lifecycle.closed = 1;
        emptyChildWindow = childIndex = 0;
        goto c5;
    b5:
        if (window->childWindows[childIndex] != 0) {
            UiObj_Destroy(window->childWindows[childIndex]);
            window->childWindows[childIndex] = emptyChildWindow;
        }
        childIndex++;
    c5:
        if (childIndex < NAME_ENTRY_CHILD_WINDOW_COUNT) goto b5;
        if (window->resourceLoader != 0) {
            ResourceLoad_RequestDestroy(window->resourceLoader);
            window->resourceLoader = 0;
        }
        if (window->header.lifecycle.destroyWhenClosed != 0) {
            UiObj_Destroy(window);
            window->header.lifecycle.destroyWhenClosed = 0;
        }
        break;
    case 2:
        if (window->nameEntryMode == 0) Text_SelectFontPaletteTwoAndClearWindowOverride();
        else Text_SelectFontPaletteZeroAndClearWindowOverride();
        gNameEntryWindow = 0;
        break;
    default:
        return Stub_ReturnZero(window, 0);
    }
    return 0;
}
#pragma opt_strength_reduction reset
#pragma pop

extern void UiObj_Create(u32, u32, void *, void *);

void NameEntry_Start(u32 nameEntryMode)
{
    u32 args[3];
    if (gNameEntryWindow != 0) return;
    args[1] = nameEntryMode;
    UiObj_Create(0, sizeof(NameEntryWindow), NameEntry_HandleWindowMessage, args);
}

u32 NameEntry_IsDone(void)
{
    u32 windowAddress = (u32)gNameEntryWindow;
    u32 done;
    switch (windowAddress) {
    default:
        done = 0;
        break;
    case 0:
        done = 1;
        break;
    }
    return done;
}

// linker-alias: gNameEntryResourceLookupName gNameEntryResourceLoadName 0x8 .data
char gNameEntryResourceLoadName[20] =
    "name\0\0\0\0"
    "name";
