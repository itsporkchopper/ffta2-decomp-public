#include "ui_object.h"

typedef struct {
    u8 pad[0x80];
    s32 b0 : 1;
    s32 b1 : 1;
    s32 b2 : 1;
    s32 closed : 1;
} UiChoiceHostStateView;

extern void UiObj_Destroy(UiObj *object);

s32 UiWindow_DestroyChoiceHostIfClosed(s32 hostAddress)
{
    UiChoiceHostStateView *host = (UiChoiceHostStateView *)hostAddress;
    if (host == 0) return 0;
    if (host->closed == 0) return hostAddress;
    UiObj_Destroy((UiObj *)host);
    return 0;
}
