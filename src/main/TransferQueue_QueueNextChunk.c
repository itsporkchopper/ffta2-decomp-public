#include "types.h"

extern void TransferQueue_Push(s32, s32, s32, s32);

#pragma opt_common_subs off
s32 TransferQueue_QueueNextChunk(s32 a, s32 b, s32 c, u32 n, u32 *done)
{
    u32 chunk;
    if (n == 0) return 1;
    chunk = n - *done;
    if (chunk >= 0x40000) chunk = 0x40000;
    TransferQueue_Push(a, b + *done, c + *done, chunk);
    *done += chunk;
    if (*done < n) return 0;
    return 1;
}
#pragma opt_common_subs reset
