#include "menu_widget_kinds.h"
typedef struct {
    s32 messageId;
    u16 *initArgs;
} MenuWidgetMessageRequestHostMessageView;
extern void MenuWidget_SubmitHostMessageRequest(MenuWidgetMessageRequestHost *host, u16 messageId);
extern void MenuWidget_PollAndReleaseHostMessageRequest(MenuWidgetMessageRequestHost *host);
extern void UiObj_SetRect(void *, s32, s32, u32, u32);
extern void UiObj_ShowTree(void *);
extern u32 Stub_ReturnZero(void *, s32);
extern void UiObj_Destroy(void *);
u32 MenuWidget_HandleMessageRequestHostMessage(MenuWidgetMessageRequestHost *window, MenuWidgetMessageRequestHostMessageView *message)
{
    u16 *initArgs;
    switch (message->messageId) {
    case 1:
        initArgs = message->initArgs;
        window->widget.kind = MENU_WIDGET_KIND_MESSAGE_REQUEST_HOST;
        window->widget.lifecycleWord = 0;
        window->messageId = *initArgs;
        window->messageRequest = 0;
        UiObj_SetRect(window, 0, 0, 0x100, 0xc0);
        UiObj_ShowTree(window);
        break;
    case 5:
        MenuWidget_SubmitHostMessageRequest(window, window->messageId);
        if (window != 0) window->widget.object.dispatchSuppressed = 0;
        window->widget.lifecycleFlags.ready = 1;
        break;
    case 8:
        if (window->messageRequest != 0) {
            MenuWidget_PollAndReleaseHostMessageRequest(window);
            if (window->messageRequest == 0) {
                window->widget.lifecycleFlags.ready = 0;
                window->widget.lifecycleFlags.closed = 1;
                if (window != 0) window->widget.object.dispatchSuppressed = 1;
                if (window->widget.lifecycleFlags.destroyWhenClosed != 0) {
                    UiObj_Destroy(window);
                    window->widget.lifecycleFlags.destroyWhenClosed = 0;
                }
            }
        }
        break;
    default:
        return Stub_ReturnZero(window, 0);
    }
    return 0;
}
