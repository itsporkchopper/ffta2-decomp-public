#include "types.h"
typedef struct { u16 textureOffsetBlocks16; } DisplayResourceHeader;
typedef struct { u16 p0, p1, dataOffsetBlocks16; } DisplayResourceEntry;
extern DisplayResourceEntry *Graphics_GetDisplayResourceEntry(DisplayResourceHeader *entryResourceAddress, u32 i);
extern u32 Graphics_CalculateDisplayTextureBytes(void *h);
extern void TransferQueue_Push(u32 a, u32 b, void *c, u32 d);
void *Graphics_QueueDisplayResourceEntryTransfer(DisplayResourceHeader *entryResourceAddress, u32 entryIndex, u32 destination)
{
    u8 *sourceBuffer = (u8 *)entryResourceAddress + entryResourceAddress->textureOffsetBlocks16 * 16;
    DisplayResourceEntry *entry = Graphics_GetDisplayResourceEntry(entryResourceAddress, entryIndex);
    sourceBuffer += entry->dataOffsetBlocks16 * 16;
    TransferQueue_Push(0, destination, sourceBuffer, Graphics_CalculateDisplayTextureBytes(entry));
    return sourceBuffer;
}
