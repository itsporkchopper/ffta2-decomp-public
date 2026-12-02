#include "menu_widget_kinds.h"

typedef struct {
    u32 sizeMode, verticalAnchorMode, transitionMode, frameStyle;
    s16 xPlacementOperand, yPlacementOperand;
    u8 pad14[4];
    u32 titleSelector, revealDelayMode;
    u32 openSoundSuppressed : 1;
    u32 g1 : 1;
    u32 g2 : 1;
    u32 textAdvanceInputSuppressed : 1;
    u32 pad : 28;
    u16 messageId;
    u16 pad26;
    u32 host;
    s16 advanceButtonMask, minimumAdvanceFrames;
    u32 choiceCallbacksEnabled : 1;
    u32 padh : 31;
} MenuWidgetCompositeChoiceRequestStorage;


extern const u16 gMenuWidgetChoiceWindowMessageIds[16];
extern const u32 gMenuWidgetChoiceWindowCallbackFlags[16];
extern u32 gTextSubstitutionToken37Value;
extern void MI_CpuFill8(void *destination, u32 fillValue, u32 byteCount);
extern void *UiWindow_CreateMessageRequest(u32 requestCreationData);
struct UiRequestOpenStatePrefixView;
extern void UiWindow_OpenRequest(struct UiRequestOpenStatePrefixView *request);
extern void Sound_PlayMenuEffect(u32);
extern u32 MenuWidget_GetSavedEntryDisplayValue(u32);

void MenuWidget_CreateCompositeChoiceWindow(MenuWidgetCompositeMenu *window, u32 choiceKind)
{
    MenuWidgetCompositeChoiceRequestStorage requestStorage;
    MI_CpuFill8(&requestStorage, 0, 0x34);
    if (choiceKind >= 0x10) {
        return;
    }
    window->choiceKind = choiceKind;
    requestStorage.host = (u32)window;
    requestStorage.messageId = gMenuWidgetChoiceWindowMessageIds[window->choiceKind];
    switch (choiceKind) {
    case 9:
    case 10:
        gTextSubstitutionToken37Value = MenuWidget_GetSavedEntryDisplayValue(window->contentId);
        break;
    }
    if (gMenuWidgetChoiceWindowCallbackFlags[window->choiceKind] != 0) {
        requestStorage.choiceCallbacksEnabled = 1;
    } else {
        requestStorage.advanceButtonMask = 3;
        requestStorage.minimumAdvanceFrames = 0;
    }
    MI_CpuFill8(&requestStorage, 0, 0x24);
    requestStorage.sizeMode = 1;
    requestStorage.frameStyle = 0;
    requestStorage.titleSelector = 0;
    requestStorage.revealDelayMode = 1;
    requestStorage.xPlacementOperand = 0x7fff;
    requestStorage.yPlacementOperand = 0x7fff;
    requestStorage.verticalAnchorMode = 0;
    requestStorage.transitionMode = 1;
    requestStorage.sizeMode = 1;
    requestStorage.textAdvanceInputSuppressed = 1;
    requestStorage.openSoundSuppressed = 1;
    window->choiceWindow = UiWindow_CreateMessageRequest((u32)&requestStorage);
    UiWindow_OpenRequest((struct UiRequestOpenStatePrefixView *)window->choiceWindow);
    Sound_PlayMenuEffect(1);
    window->choiceResult = 0;
}
