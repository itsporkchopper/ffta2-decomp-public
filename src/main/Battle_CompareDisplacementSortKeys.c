#include "types.h"

s32 Battle_CompareDisplacementSortKeys(s32 *a, s32 *b)
{
    if (a[1] < b[1]) return -1;
    if (a[1] > b[1]) return 1;
    return 0;
}
