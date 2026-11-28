#include "types.h"
extern u32 UiObj_Create(s32 existingObjectAddress, s32 objectByteCount, void *messageHandler, void *initializationMessage);
extern void UiWindow_HandleEntryUnitGrowthLayoutMessage(void);
void UiWindow_CreateEntryResultsLayoutChild(u32 layoutResourceAddress)
{
    struct { u32 layoutResourceAddress; u32 pad; void *initializationParameters; u32 pad2; } initializationEnvelope;
    initializationEnvelope.layoutResourceAddress = layoutResourceAddress;
    initializationEnvelope.initializationParameters = &initializationEnvelope;
    UiObj_Create(0, 0x80, UiWindow_HandleEntryUnitGrowthLayoutMessage, &initializationEnvelope.pad);
}
