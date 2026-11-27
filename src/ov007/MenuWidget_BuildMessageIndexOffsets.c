#include "types.h"

extern u32 MenuWidget_CollectFlagEnabledMessageIndicesOrDefault(u32 a, u32 b);
extern u32 MenuWidget_CollectFlaggedMessageIndices(u32 a, u32 b);

u32 MenuWidget_BuildMessageIndexOffsets(u32 sel, u32 a, u32 b)
{
    u32 r = 0;
    switch (sel) {
    case 0:
        r = MenuWidget_CollectFlagEnabledMessageIndicesOrDefault(a, b);
        break;
    case 1:
        r = MenuWidget_CollectFlaggedMessageIndices(a, b);
        break;
    }
    return r;
}
