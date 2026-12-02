#include "types.h"

s32 Battle_CompareDisplacementSortKeys(s32 *leftEntry, s32 *rightEntry)
{
    if (leftEntry[1] < rightEntry[1]) return -1;
    if (leftEntry[1] > rightEntry[1]) return 1;
    return 0;
}
