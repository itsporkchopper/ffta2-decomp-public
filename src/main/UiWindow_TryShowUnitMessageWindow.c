#include "types.h"

typedef struct UiUnitMessageWindowOptionsView {
    u16 messageIdOverride;
    u8 textAlignmentMode;
    u8 b3;
    s32 suppressShowTransition : 1;
    s32 suppressHideTransition : 1;
    s32 extraImagesEnabled : 1;
    s32 textHalfIntensity : 1;
    s32 forceTextAlignment : 1;
    s32 statusPaletteCycleSuppressed : 1;
} UiUnitMessageWindowOptionsView;

typedef struct UiUnitMessageWindowPrefixView {
    u8 pad[0x7c];
    s32 sharedWindowId;
    s32 unitAddress;
    u8 windowState;
    u8 layoutVariantIndex;
    u16 messageId;
    u8 textAlignmentMode;
    u8 pad89[0x0f];
    u32 pad98a : 3;
    u32 extraImagesEnabled : 1;
    u32 textHalfIntensity : 1;
    u32 statusPaletteCycleSuppressed : 1;
    u32 faceTextRefreshPending : 1;
    u32 faceAndTextCleared : 1;
} UiUnitMessageWindowPrefixView;

typedef struct UiUnitMessageTransitionPairView { u8 b[16]; } UiUnitMessageTransitionPairView;
struct Obj;
extern UiUnitMessageTransitionPairView gUiWindowUnitFaceTextVariantZeroTransitionPreset[];
extern struct Obj *UiWindow_FindActiveSharedMessageWindow(s32 sharedWindowId);
extern UiUnitMessageWindowPrefixView *UiWindow_FindSharedMessageWindowWithoutPendingFaceLoad(s32 sharedWindowId);
extern void UiWindow_HideAndOptionallyClearSharedMessageWindow(UiUnitMessageWindowPrefixView *window, s32 clearFaceAndText);
extern s32 Unit_GetProperty(s32 unitAddress, s32 propertyId);
extern s32 UiWindow_RefreshUnitFaceTexture(UiUnitMessageWindowPrefixView *window);
extern void UiObj_ConfigureTransitionSlot(UiUnitMessageWindowPrefixView *object, s32 transitionSlotIndex, void *descriptor);
extern void UiObj_ShowTree(UiUnitMessageWindowPrefixView *object);

static inline s32 g0(UiUnitMessageWindowOptionsView *options) { if (options == 0) return 0; return options->suppressShowTransition; }
static inline s32 g1(UiUnitMessageWindowOptionsView *options) { if (options == 0) return 0; return options->suppressHideTransition; }
static inline s32 g2(UiUnitMessageWindowOptionsView *options) { if (options == 0) return 0; return options->extraImagesEnabled; }
static inline s32 g3(UiUnitMessageWindowOptionsView *options) { if (options == 0) return 0; return options->textHalfIntensity; }
static inline s32 g5(UiUnitMessageWindowOptionsView *options) { if (options == 0) return 0; return options->statusPaletteCycleSuppressed; }

#pragma opt_lifetimes off
s32 UiWindow_TryShowUnitMessageWindow(s32 sharedWindowId, s32 unitAddress, UiUnitMessageWindowOptionsView *options)
{
    s32 extraImagesEnabled;
    s32 statusPaletteCycleSuppressed;
    UiUnitMessageWindowPrefixView *messageWindow;
    s32 textHalfIntensity;
    s32 textAlignmentMode;
    u32 messageId;
    s32 showTransitionAddress = 0;
    volatile void *hideTransitionDescriptor = 0;

    if (unitAddress == 0) return 0;
    messageWindow = (UiUnitMessageWindowPrefixView *)UiWindow_FindActiveSharedMessageWindow(sharedWindowId);
    if (options == 0 || (messageId = options->messageIdOverride) == 0) messageId = (u16)Unit_GetProperty(unitAddress, 9);
    if (options) extraImagesEnabled = options->extraImagesEnabled; else extraImagesEnabled = 0;
    if (options) textHalfIntensity = options->textHalfIntensity; else textHalfIntensity = 0;
    if (options) textAlignmentMode = options->textAlignmentMode; else textAlignmentMode = 0;
    textAlignmentMode = (u8)textAlignmentMode;
    if (options) statusPaletteCycleSuppressed = options->statusPaletteCycleSuppressed; else statusPaletteCycleSuppressed = 0;
    if (options) {
        if (options->forceTextAlignment) textAlignmentMode = 1;
    }
    if (messageWindow) UiWindow_HideAndOptionallyClearSharedMessageWindow(messageWindow, 1);
    messageWindow = UiWindow_FindSharedMessageWindowWithoutPendingFaceLoad(sharedWindowId);
    if (messageWindow == 0) return 0;
    messageWindow->sharedWindowId = sharedWindowId;
    messageWindow->unitAddress = unitAddress;
    messageWindow->messageId = messageId;
    messageWindow->extraImagesEnabled = extraImagesEnabled;
    messageWindow->textHalfIntensity = textHalfIntensity;
    messageWindow->textAlignmentMode = textAlignmentMode;
    messageWindow->statusPaletteCycleSuppressed = statusPaletteCycleSuppressed;
    if (UiWindow_RefreshUnitFaceTexture(messageWindow) == 0) return 0;
    {
        s32 suppressShowTransition;
        if (options) suppressShowTransition = options->suppressShowTransition; else suppressShowTransition = 0;
        if (suppressShowTransition == 0) showTransitionAddress = (s32)&gUiWindowUnitFaceTextVariantZeroTransitionPreset[messageWindow->layoutVariantIndex];
    }
    UiObj_ConfigureTransitionSlot(messageWindow, 0, (void *)showTransitionAddress);
    {
        s32 suppressHideTransition;
        if (options) suppressHideTransition = options->suppressHideTransition; else suppressHideTransition = 0;
        if (suppressHideTransition == 0) hideTransitionDescriptor = (u8 *)&gUiWindowUnitFaceTextVariantZeroTransitionPreset[messageWindow->layoutVariantIndex] + 8;
    }
    UiObj_ConfigureTransitionSlot(messageWindow, 1, hideTransitionDescriptor);
    UiObj_ShowTree(messageWindow);
    messageWindow->faceAndTextCleared = 0;
    return 1;
}
