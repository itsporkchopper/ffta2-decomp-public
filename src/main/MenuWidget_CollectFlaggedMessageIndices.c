#include "types.h"

extern s32 SaveData_GetFlag(u32);

u32 MenuWidget_CollectFlaggedMessageIndices(u8 *messageIndicesOut, u32 maxCount)
{
    s32 i;
    u32 collectedCount;
    u8 *messageIndicesOutCopy = messageIndicesOut;
    u32 maxCountCopy = maxCount;
    s32 zero;
    s32 one;
    s32 flagSet;
    collectedCount = 0;
    i = 0;
    zero = 0;
    one = 1;
    goto cond;
body:
    flagSet = SaveData_GetFlag((u16)(i + 0x654)) ? one : zero;
    if (flagSet == 0) goto next;
    if (messageIndicesOutCopy != 0 && maxCountCopy != 0) messageIndicesOutCopy[collectedCount] = i;
    collectedCount = (collectedCount + 1) & 0xff;
    if (maxCountCopy == 0) goto next;
    if (collectedCount >= maxCountCopy) goto done;
next:
    i++;
cond:
    if (i < 0x48) goto body;
done:
    return collectedCount;
}
