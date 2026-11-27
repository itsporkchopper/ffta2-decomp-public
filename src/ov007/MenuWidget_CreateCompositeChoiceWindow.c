#include "types.h"

typedef struct {
    u32 f0, f4, f8, fc;
    s16 f10, f12;
    u8 pad14[4];
    u32 f18, f1c;
    u32 g0 : 1;
    u32 g1 : 1;
    u32 g2 : 1;
    u32 g3 : 1;
    u32 pad : 28;
    u16 messageId;
    u16 pad26;
    u32 host;
    s16 f2c, f2e;
    u32 h0 : 1;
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
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern u32 UiWindow_CreateMessageRequest(void *p);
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
        requestStorage.h0 = 1;
    } else {
        requestStorage.f2c = 3;
        requestStorage.f2e = 0;
    }
    MI_CpuFill8(&requestStorage, 0, 0x24);
    requestStorage.f0 = 1;
    requestStorage.fc = 0;
    requestStorage.f18 = 0;
    requestStorage.f1c = 1;
    requestStorage.f10 = 0x7fff;
    requestStorage.f12 = 0x7fff;
    requestStorage.f4 = 0;
    requestStorage.f8 = 1;
    requestStorage.f0 = 1;
    requestStorage.g3 = 1;
    requestStorage.g0 = 1;
    window->choiceWindow = UiWindow_CreateMessageRequest(&requestStorage);
    UiWindow_OpenRequest();
    Sound_PlayMenuEffect(1);
    window->choiceResult = 0;
}
