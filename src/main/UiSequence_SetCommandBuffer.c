#include "types.h"

void UiSequence_SetCommandBuffer(u8 *sequenceObject, u32 commandBuffer, u8 n)
{
    if (commandBuffer != 0 && n != 0) {
        *(u32 *)(sequenceObject + 0x9c) = commandBuffer;
        sequenceObject[0xa1] = n;
    }
}
