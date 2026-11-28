#include "types.h"

extern void UiObj_Create(u32 objectStorage, u32 byteCount, void *messageHandler, void *initMessage);
extern s32 MenuWidget_HandleScrollIndicatorMessage(u8 *indicator, u32 *message);

void MenuWidget_CreateScrollIndicator(u32 layoutResource)
{
    struct { u32 layoutResource; u32 b; u32 *initArguments; u32 d; } s;
    s.layoutResource = layoutResource;
    s.initArguments = &s.layoutResource;
    UiObj_Create(0, 0x84, MenuWidget_HandleScrollIndicatorMessage, &s.b);
}
