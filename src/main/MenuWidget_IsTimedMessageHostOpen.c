#include "types.h"
typedef struct {
    u8 pad0[0x7c];
    u8 state;
    u8 pad7d[0x1f];
    void *loadedMessageRequest;
} MenuWidgetTimedMessageHostView;
extern s32 UiWindow_QueryRequestLifecycleCode(void *);
s32 MenuWidget_IsTimedMessageHostOpen(MenuWidgetTimedMessageHostView *host)
{
    s32 lifecycleCode;
    if (host == 0) return 0;
    if (host->state != 0) return 0;
    if (host->loadedMessageRequest == 0) return 0;
    lifecycleCode = UiWindow_QueryRequestLifecycleCode(host->loadedMessageRequest);
    switch (lifecycleCode) { case 3: case 4: return 1; default: return 0; }
}
