#include "types.h"

s32 Graphics_CompareCommandSortKeysDescending(s32 *a, s32 *b) {
    return b[2] - a[2];
}
