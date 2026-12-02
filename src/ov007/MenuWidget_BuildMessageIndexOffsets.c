#include "types.h"

extern u32 MenuWidget_CollectFlagEnabledMessageIndicesOrDefault(u8 *messageIndices, u32 maxCountArg);
extern u32 MenuWidget_CollectFlaggedMessageIndices(u32 messageIndicesOut, u32 maxCount);

u32 MenuWidget_BuildMessageIndexOffsets(u32 variant, u32 indexOffsetsOut, u32 maximumIndexCount)
{
    u32 indexCount = 0;
    switch (variant) {
    case 0:
        indexCount = MenuWidget_CollectFlagEnabledMessageIndicesOrDefault((u8 *)indexOffsetsOut, maximumIndexCount);
        break;
    case 1:
        indexCount = MenuWidget_CollectFlaggedMessageIndices(indexOffsetsOut, maximumIndexCount);
        break;
    }
    return indexCount;
}
