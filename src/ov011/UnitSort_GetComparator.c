#include "types.h"

extern s32 gUnitSortComparators[];

s32 UnitSort_GetComparator(s32 i) {
    return gUnitSortComparators[i];
}
