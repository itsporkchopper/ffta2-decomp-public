#include "types.h"
extern u32 UiObj_Create(s32 existingObjectAddress, s32 objectByteCount, void *messageHandler, void *initializationMessage);
extern void UiWindow_HandleSegmentedTextRequest(void);
void UiWindow_CreateSegmentedTextRequest(u32 requestParametersAddress, u32 layoutResourceAddress)
{
    struct { u32 x; u32 requestParametersAddress; u32 layoutResourceAddress; } initializationMessage;
    initializationMessage.requestParametersAddress = requestParametersAddress;
    initializationMessage.layoutResourceAddress = layoutResourceAddress;
    UiObj_Create(0, 0xe0, UiWindow_HandleSegmentedTextRequest, &initializationMessage);
}
