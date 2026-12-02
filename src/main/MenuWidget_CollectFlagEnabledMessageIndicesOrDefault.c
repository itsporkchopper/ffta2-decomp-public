#include "types.h"

extern u32 MenuWidget_CollectFlagEnabledMessageIndices(u8 *, u32 maxCountArg);

u32 MenuWidget_CollectFlagEnabledMessageIndicesOrDefault(u8 *messageIndices, u32 maxCountArg)
{
    u32 count = MenuWidget_CollectFlagEnabledMessageIndices(messageIndices, maxCountArg);
    if (count == 0) *messageIndices = count = 1;
    return count;
}
