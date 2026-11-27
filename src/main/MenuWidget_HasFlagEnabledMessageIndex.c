#include "types.h"

extern u32 MenuWidget_CollectFlagEnabledMessageIndices(u8 *, u32);

s32 MenuWidget_HasFlagEnabledMessageIndex(void)
{
    if (MenuWidget_CollectFlagEnabledMessageIndices(0, 1) != 0) return 1;
    return 0;
}
