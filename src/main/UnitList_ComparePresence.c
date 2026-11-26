#include "types.h"
s32 UnitList_ComparePresence(u32 *pa, u32 *pb)
{
    u32 a = *pa;
    u32 b = *pb;
    if (a == b)
        return 0;
    if (a == 0)
        return 1;
    return -(b == 0);
}
