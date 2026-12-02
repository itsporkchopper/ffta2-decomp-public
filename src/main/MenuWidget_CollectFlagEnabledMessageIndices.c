#include "types.h"

extern s32 MenuWidget_IsMessageIndexFlagEnabled(s32);

u32 MenuWidget_CollectFlagEnabledMessageIndices(u8 *messageIndicesOutArg, u32 maxCountArg)
{
    s32 i;
    u32 collectedCount;
    u8 *messageIndicesOut = messageIndicesOutArg;
    u32 maxCount = maxCountArg;
    collectedCount = 0;
    i = 0;
    goto cond;
body:
    if (MenuWidget_IsMessageIndexFlagEnabled(i) == 0) goto next;
    if (messageIndicesOut != 0 && maxCount != 0) messageIndicesOut[collectedCount] = i;
    collectedCount = (collectedCount + 1) & 0xff;
    if (maxCount == 0) goto next;
    if (collectedCount >= maxCount) goto done;
next:
    i++;
cond:
    if (i < 0x41) goto body;
done:
    return collectedCount;
}
