#include "types.h"

u32 Shop_GetRecipeSlotIndicatorGroup(u8 *p, u32 i)
{
    switch (i) {
    case 0: return p[6];
    case 1: return p[0xa];
    case 2: return p[0xe];
    case 3: return p[0x12];
    case 4: return p[0x16];
    case 5: return p[0x1a];
    case 6: return p[0x1e];
    case 7: return p[0x22];
    case 8: return p[0x26];
    case 9: return p[0x2a];
    }
    return 0;
}
