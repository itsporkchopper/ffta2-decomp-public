#include "types.h"
extern u32 UiObj_Create(s32 existingObjectAddress, s32 objectByteCount, void *messageHandlerAddress, void *initializationMessage);
extern void UiWindow_HandleEntryResultsListMessage(void);
void UiWindow_CreateEntryResultsList(u16 entryId, u32 b, u32 layoutResourceAddress)
{
    struct { u16 entryId; u32 f4; u32 layoutResourceAddress; u32 fc; void *initializationParameters; u32 f14; } creationPacket;
    creationPacket.entryId = entryId;
    creationPacket.f4 = b;
    creationPacket.layoutResourceAddress = layoutResourceAddress;
    creationPacket.initializationParameters = &creationPacket;
    UiObj_Create(0, 0xe8, UiWindow_HandleEntryResultsListMessage, &creationPacket.fc);
}
