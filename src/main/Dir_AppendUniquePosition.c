#include "types.h"
#pragma opt_strength_reduction off
s32 Dir_AppendUniquePosition(u8 *list, s32 x, s32 y, s32 n, s32 max) {
    s32 i = 0;
    if (n > 0) {
        do {
            if (x == list[i * 2] && y == ((u8 *)((u8 *)list + i * 2))[1]) return n;
            i++;
        } while (i < n);
    }
    if (n >= max) return max;
    list[n * 2] = x;
    ((u8 *)((u8 *)list + n * 2))[1] = y;
    return n + 1;
}
