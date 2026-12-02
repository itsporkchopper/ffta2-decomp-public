#include "types.h"

extern s32 TransferQueue_Push(u32 transferKind, u32 destination, u32 sourceBuffer, u32 byteCount);

#pragma opt_common_subs off
s32 TransferQueue_QueueNextChunk(u32 transferKind, u32 destination, u32 sourceBuffer, u32 totalByteCount, u32 *transferByteOffset)
{
    u32 chunkByteCount;
    if (totalByteCount == 0) return 1;
    chunkByteCount = totalByteCount - *transferByteOffset;
    if (chunkByteCount >= 0x40000) chunkByteCount = 0x40000;
    TransferQueue_Push(transferKind, destination + *transferByteOffset, sourceBuffer + *transferByteOffset, chunkByteCount);
    *transferByteOffset += chunkByteCount;
    if (*transferByteOffset < totalByteCount) return 0;
    return 1;
}
#pragma opt_common_subs reset
