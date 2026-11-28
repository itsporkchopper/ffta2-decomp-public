#include "types.h"

typedef struct {
    u32 sizeMode, verticalAnchorMode, transitionMode, frameStyle;
    s16 xPlacementOperand, yPlacementOperand;
    u8 pad14[4];
    u32 titleSelector, revealDelayMode;
    u32 g0 : 1;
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

typedef struct {
    u8 pad0[0x86];
    u16 entryId;
    u8 pad88[0xd1 - 0x88];
    u8 choiceKind;
    u16 choiceResult;
    u16 choiceDelayCounter;
    u8 padd6[0xf8 - 0xd6];
    u32 choiceWindow;
} MenuWidgetCompositeChoiceAccess;

extern u16 gMenuWidgetChoiceWindowMessageIds[];
extern u32 gMenuWidgetChoiceWindowCallbackFlags[];
extern u32 gTextSubstitutionToken37Value;
extern void MI_CpuFill8(void *destination, u32 fillValue, u32 byteCount);
extern u32 UiWindow_CreateMessageRequest(void *requestParameters);
extern void UiWindow_OpenRequest(void);
extern void Sound_PlayMenuEffect(u32);
extern u32 MenuWidget_GetSavedEntryDisplayValue(u32);

void MenuWidget_CreateCompositeChoiceWindow(MenuWidgetCompositeChoiceAccess *window, u32 choiceKind)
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
        gTextSubstitutionToken37Value = MenuWidget_GetSavedEntryDisplayValue(window->entryId);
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
    requestStorage.g0 = 1;
    window->choiceWindow = UiWindow_CreateMessageRequest(&requestStorage);
    UiWindow_OpenRequest();
    Sound_PlayMenuEffect(1);
    window->choiceResult = 0;
}
