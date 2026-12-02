#include "types.h"
typedef struct { u8 pad[0x80]; u32 pad0 : 3; s32 closed : 1; } MenuWidgetMessageHostView;
extern void UiObj_Destroy(MenuWidgetMessageHostView *);
void *MenuWidget_DestroyTimedMessageHostIfClosed(MenuWidgetMessageHostView *host)
{
    if (host == 0) return 0;
    if (!host->closed) return host;
    UiObj_Destroy(host);
    return 0;
}
