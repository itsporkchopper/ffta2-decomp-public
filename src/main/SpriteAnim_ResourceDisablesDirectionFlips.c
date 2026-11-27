#include "types.h"

s32 SpriteAnim_ResourceDisablesDirectionFlips(s32 v)
{
    if (v == 0x8f) return 1;
    if (v == 0x91) return 1;
    if (v == 0x92) return 1;
    if (v == 0x93) return 1;
    if (v == 0x94) return 1;
    if (v == 0x95) return 1;
    if (v == 0x96) return 1;
    if (v == 0x97) return 1;
    if (v == 0x98) return 1;
    return 0;
}
