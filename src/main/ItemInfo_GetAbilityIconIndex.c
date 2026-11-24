#include "types.h"

u32 ItemInfo_GetAbilityIconIndex(u32 a)
{
    if (a >= 1 && a <= 0x335) return 1;
    if (a >= 0x336 && a <= 0x336 + 0x1c) return 2;
    if (a >= 0x353 && a <= 0x353 + 0x27) return 3;
    return 0;
}
