#include "types.h"
extern u32 Graphics_CalculateDisplayTreeStorageSize(u32 a, u32 b, u32 c, u32 d);
u32 Graphics_CalculateDisplayInstanceStorageSize(u32 nodeResource, u32 entryResource)
{
    return Graphics_CalculateDisplayTreeStorageSize(nodeResource, entryResource, 0, 0) + 0x20;
}
