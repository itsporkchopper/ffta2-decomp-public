#include "types.h"
extern void *UiObj_Create(s32 objectStorage, s32 size, void *handlerAddress, void *initMessage);
extern void UiWindow_HandleUnitGrowthResultMessage(void);
void *UiWindow_CreateUnitGrowthResult(u32 parameters)
{
    struct { u32 x; u32 parameters; u32 y; } initializationMessage;
    initializationMessage.parameters = parameters;
    return UiObj_Create(0, 0x9c, UiWindow_HandleUnitGrowthResultMessage, &initializationMessage);
}
