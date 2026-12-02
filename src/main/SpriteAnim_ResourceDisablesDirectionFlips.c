#include "types.h"

s32 SpriteAnim_ResourceDisablesDirectionFlips(s32 resourceId)
{
    if (resourceId == 0x8f) return 1;
    if (resourceId == 0x91) return 1;
    if (resourceId == 0x92) return 1;
    if (resourceId == 0x93) return 1;
    if (resourceId == 0x94) return 1;
    if (resourceId == 0x95) return 1;
    if (resourceId == 0x96) return 1;
    if (resourceId == 0x97) return 1;
    if (resourceId == 0x98) return 1;
    return 0;
}
