#include "types.h"
extern void *UiObj_Create(s32 existingObjectAddress, s32 objectSizeBytes, void *messageHandler, void *initializationMessage);
extern void UiWindow_HandleEntryResultsMessageChild(void);
void *UiWindow_CreateEntryResultsMessageChild(u32 layoutResourceAddress)
{
    struct { u32 layoutResourceAddress; u32 f4; void *initializationParameters; u32 fc; } initializationStorage;
    initializationStorage.layoutResourceAddress = layoutResourceAddress;
    initializationStorage.initializationParameters = &initializationStorage;
    return UiObj_Create(0, 0x80, UiWindow_HandleEntryResultsMessageChild, &initializationStorage.f4);
}
