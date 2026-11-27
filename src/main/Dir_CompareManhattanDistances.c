#include "types.h"
extern s32 abs(s32 v);
s32 Dir_CompareManhattanDistances(s8 *a, s8 *b) {
    s32 d1 = abs(a[0]) + abs(a[1]);
    s32 d2 = abs(b[0]) + abs(b[1]);
    if (d1 < d2) return -1;
    if (d1 > d2) return 1;
    return 0;
}
