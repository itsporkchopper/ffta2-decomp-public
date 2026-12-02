#include "types.h"

#pragma opt_strength_reduction off
typedef struct { u8 pad[4]; s8 inUse; s8 superseded; s8 saveSlotIndex; u8 pad2[0x25]; } E;

s32 SaveMenu_FindSlotPayloadIndex(u8 *directoryBlock, s32 saveSlotIndex)
{
    s32 i;
    i = 0;
    goto c;
b:
    {
        E *payloadEntry = &((E *)(directoryBlock + 0x2c))[i];
        if (payloadEntry->inUse != 0 && payloadEntry->superseded == 0 && saveSlotIndex == payloadEntry->saveSlotIndex) return i;
    }
    i++;
c:
    if (i < 4) goto b;
    return -1;
}
