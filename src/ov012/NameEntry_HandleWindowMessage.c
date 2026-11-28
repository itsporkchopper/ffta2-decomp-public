#include "types.h"

typedef struct {
    u8 pad[0x80];
    s32 ready : 1;
    s32 closeRequested : 1;
    s32 closeStarted : 1;
    s32 closeComplete : 1;
    s32 b4 : 1;
} NameEntryChildLifecycleView;

typedef struct {
    u8 pad[0x78];
    u32 f78_0 : 7;
    u32 f78_7 : 1;
    u32 pad78 : 24;
    s32 f7c;
    s32 ready : 1;
    s32 closeRequested : 1;
    s32 closeStarted : 1;
    s32 closeComplete : 1;
    s32 destroyAfterClose : 1;
    u32 padbits : 27;
    u8 lifecycleState;
    u8 nameEntryMode;
    u8 keyboardLayout;
    u8 keyboardVariant;
    u8 inputFocusGroup;
    u8 pad89;
    s16 pendingMessageResult;
    u32 actionAvailabilityFlags;
    u8 rememberedFocusGroup;
    u8 pad91[0x98 - 0x91];
    u8 hitRectsStorage[0x1dc - 0x98];
    NameEntryChildLifecycleView *childWindows[7];
    u32 pendingMessageRequestAddress;
    u32 childClosurePending;
    void *resourceLoader;
} NameEntryWindowState;

extern NameEntryWindowState *gNameEntryWindow;
extern u8 gNameEntryResourceLoadDescriptors[];
extern u8 gNameEntryResourceLookupName[];

extern void *ResourceLoad_Start(void *, u32, void *);
extern void Text_SelectFontPaletteOneWithWindowOverride(void);
extern void UiObj_SetRect(void *, s32, s32, u32, u32);
extern void UiObj_ShowTree(void);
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
extern void NameEntry_SetInputBlocked(NameEntryWindowState *, u32);
extern void NameEntry_RefreshActionAvailability(NameEntryWindowState *);
extern void NameEntry_SetInputFocus(NameEntryWindowState *, u32, u32);
extern void HitRects_Unregister(void *);
extern NameEntryChildLifecycleView *NameEntry_PollChildDestruction(NameEntryChildLifecycleView *);
extern void UiObj_HideTree(NameEntryWindowState *);
extern void NameEntry_PollPendingWindow(NameEntryWindowState *);
extern void NameEntry_ProcessInput(NameEntryWindowState *);
extern void NameEntry_DispatchInputCommand(NameEntryWindowState *, u32);
extern s32 NameEntry_NavigateInputFocus(NameEntryWindowState *, u32, u32, u32, u32);
extern void UiObj_Destroy(void *);
extern void ResourceLoad_RequestDestroy(void *);
extern void Text_SelectFontPaletteTwoAndClearWindowOverride(void);
extern void Text_SelectFontPaletteZeroAndClearWindowOverride(void);
extern s32 Stub_ReturnZero(NameEntryWindowState *, u32);

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
s32 NameEntry_HandleWindowMessage(NameEntryWindowState *window, u32 *message)
{
    s32 childIndex;
    void *z;
    void *layoutResourcePayload;
    u32 destinationFocusGroup;
    switch (message[0]) {
    case 1:
        gNameEntryWindow = window;
        window->nameEntryMode = message[1];
        z = childIndex = 0;
        goto c1;
    b1:
        window->childWindows[childIndex] = z;
        childIndex++;
    c1:
        if (childIndex < 7) goto b1;
        window->pendingMessageRequestAddress = 0;
        window->childClosurePending = 0;
        window->lifecycleState = 0;
        window->keyboardLayout = 0;
        window->keyboardVariant = 0;
        window->inputFocusGroup = 5;
        window->actionAvailabilityFlags = 0;
        window->rememberedFocusGroup = 5;
        window->resourceLoader = ResourceLoad_Start(gNameEntryResourceLoadDescriptors, 8, window);
        Text_SelectFontPaletteOneWithWindowOverride();
        UiObj_SetRect(window, 0, 0, 0x100, 0xc0);
        break;
    case 7:
        UiObj_ShowTree();
        break;
    case 3:
        window->lifecycleState = 1;
        layoutResourcePayload = ResourceLoad_GetFilePayloadByKey(window->resourceLoader, gNameEntryResourceLookupName);
        HitRects_Init(window->hitRectsStorage);
        window->childWindows[0] = NameEntry_CreateLayout0Window(window->nameEntryMode, layoutResourcePayload);
        window->childWindows[1] = NameEntry_CreateModeTextWindow(window->nameEntryMode, layoutResourcePayload);
        window->childWindows[2] = NameEntry_CreateKeyboardWindow(window->nameEntryMode, window->keyboardLayout, window->keyboardVariant, -1, -1, layoutResourcePayload, window);
        window->childWindows[3] = NameEntry_CreateLayout10Window(window->nameEntryMode, layoutResourcePayload);
        window->childWindows[4] = NameEntry_CreateLayoutSelectorWindow(window->nameEntryMode, window->keyboardLayout, -1, layoutResourcePayload, window);
        window->childWindows[5] = NameEntry_CreateActionWindow(window->nameEntryMode, window->keyboardVariant, -1, layoutResourcePayload, window);
        window->childWindows[6] = NameEntry_CreateTextSlotsWindow(window->nameEntryMode, layoutResourcePayload, window);
        if (window != 0) window->f78_7 = 0;
        Sound_PlayMenuEffect(12);
        break;
    case 8:
        if (window->ready == 0 && window->lifecycleState == 1) {
            s32 allChildrenReady = 1;
            childIndex = 0;
            goto c2;
        b2:
            {
                NameEntryChildLifecycleView *childWindow = window->childWindows[childIndex];
                s32 childReady = childWindow != 0 ? childWindow->ready : 1;
                if (childReady == 0) allChildrenReady = 0;
            }
            childIndex++;
        c2:
            if (childIndex < 7) goto b2;
            window->ready = allChildrenReady;
            if (window->ready == 0) break;
            HitRects_Register(window->hitRectsStorage);
            NameEntry_SetInputBlocked(window, 0);
            NameEntry_RefreshActionAvailability(window);
            NameEntry_SetInputFocus(window, 0, 0);
            window->lifecycleState = 2;
        }
        if (window->closeRequested != 0) {
            HitRects_Unregister(window->hitRectsStorage);
            childIndex = 0;
            goto c3;
        b3:
            {
                NameEntryChildLifecycleView *closingChild = window->childWindows[childIndex];
                if (closingChild != 0 && closingChild->closeStarted == 0 && closingChild->closeComplete == 0) {
                    closingChild->ready = 0;
                    closingChild->closeRequested = 1;
                    closingChild->closeStarted = 1;
                }
            }
            childIndex++;
        c3:
            if (childIndex < 7) goto b3;
            window->closeRequested = 0;
            window->childClosurePending = 1;
        } else if (window->childClosurePending != 0) {
            childIndex = 0;
            goto c4;
        b4:
            {
                NameEntryChildLifecycleView *remainingChild = NameEntry_PollChildDestruction(window->childWindows[childIndex]);
                window->childWindows[childIndex] = remainingChild;
                if (remainingChild != 0) return 0;
            }
            childIndex++;
        c4:
            if (childIndex < 7) goto b4;
            window->childClosurePending = 0;
            UiObj_HideTree(window);
        } else {
            NameEntry_PollPendingWindow(window);
        }
        break;
    case 12:
        if (window->ready != 0) NameEntry_ProcessInput(window);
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
        window->rememberedFocusGroup = 5;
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
            case 1: destinationFocusGroup = (window->rememberedFocusGroup == 2) ? 2 : 0; break;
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
            case 0: destinationFocusGroup = (window->rememberedFocusGroup == 2) ? 2 : 0; break;
            case 1: destinationFocusGroup = 1; break;
            }
            break;
        }
        return NameEntry_NavigateInputFocus(window, destinationFocusGroup, sourceFocusGroup, navigationDirection, message[2]);
    }
    case 4:
        if (window != 0) window->f78_7 = 1;
        break;
    case 6:
        window->closeComplete = 1;
        z = childIndex = 0;
        goto c5;
    b5:
        if (window->childWindows[childIndex] != 0) {
            UiObj_Destroy(window->childWindows[childIndex]);
            window->childWindows[childIndex] = z;
        }
        childIndex++;
    c5:
        if (childIndex < 7) goto b5;
        if (window->resourceLoader != 0) {
            ResourceLoad_RequestDestroy(window->resourceLoader);
            window->resourceLoader = 0;
        }
        if (window->destroyAfterClose != 0) {
            UiObj_Destroy(window);
            window->destroyAfterClose = 0;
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
