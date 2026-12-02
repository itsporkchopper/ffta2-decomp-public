#include "types.h"
extern void *UiObj_Create(s32 objectStorage, s32 size, void *handlerAddress, void *initMessage);
extern void UiWindow_HandleItemRewardIndicatorMessage(void);
void *UiWindow_CreateItemRewardIndicator(u32 layoutResource)
{
    struct { u32 a; u32 f4; void *f8; u32 fc; } initMessage;
    initMessage.a = layoutResource;
    initMessage.f8 = &initMessage;
    return UiObj_Create(0, 0x88, UiWindow_HandleItemRewardIndicatorMessage, &initMessage.f4);
}
