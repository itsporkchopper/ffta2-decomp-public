#include "types.h"

extern u32 MenuWidget_CollectFlagEnabledMessageIndices(u8 *);

void MenuWidget_CollectFlagEnabledMessageIndicesOrDefault(u8 *a)
{
    if (MenuWidget_CollectFlagEnabledMessageIndices(a) == 0) *a = 1;
}
