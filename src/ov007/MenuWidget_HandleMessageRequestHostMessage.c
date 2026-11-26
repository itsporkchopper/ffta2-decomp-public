#include "types.h"
typedef struct {
    u8 pad0[0x78];
    u32 g0 : 7;
    u32 g7 : 1;
    u32 gr : 24;
    u8 f7c;
    u8 pad7d[3];
    u32 h0 : 1;
    u32 h1 : 2;
    u32 h3 : 1;
    s32 h4 : 1;
    u32 hr : 27;
    u16 requestOperand;
    u16 pad86;
    u32 requestWindow;
} MenuWidgetMessageRequestHostView;
typedef struct {
    s32 messageId;
    u16 *initArgs;
} MenuWidgetMessageRequestHostMessageView;
extern void MenuWidget_SubmitHostMessageRequest(MenuWidgetMessageRequestHostView *a, u16 b);
extern void MenuWidget_PollAndReleaseHostMessageRequest(MenuWidgetMessageRequestHostView *a);
extern void UiObj_SetRect(void *, s32, s32, u32, u32);
extern void UiObj_ShowTree(void *);
extern u32 Stub_ReturnZero(void *, s32);
extern void UiObj_Destroy(void *);
u32 MenuWidget_HandleMessageRequestHostMessage(MenuWidgetMessageRequestHostView *window, MenuWidgetMessageRequestHostMessageView *message)
{
    u16 *initArgs;
    switch (message->messageId) {
    case 1:
        initArgs = message->initArgs;
        window->f7c = 0x18;
        *(u32 *)((u8 *)window + 0x80) = 0;
        window->requestOperand = *initArgs;
        window->requestWindow = 0;
        UiObj_SetRect(window, 0, 0, 0x100, 0xc0);
        UiObj_ShowTree(window);
        break;
    case 5:
        MenuWidget_SubmitHostMessageRequest(window, window->requestOperand);
        if (window != 0) window->g7 = 0;
        window->h0 = 1;
        break;
    case 8:
        if (window->requestWindow != 0) {
            MenuWidget_PollAndReleaseHostMessageRequest(window);
            if (window->requestWindow == 0) {
                window->h0 = 0;
                window->h3 = 1;
                if (window != 0) window->g7 = 1;
                if (window->h4 != 0) {
                    UiObj_Destroy(window);
                    window->h4 = 0;
                }
            }
        }
        break;
    default:
        return Stub_ReturnZero(window, 0);
    }
    return 0;
}
