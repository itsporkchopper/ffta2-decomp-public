#include "types.h"
extern s32 Dir_CompareManhattanDistances(s8 *a, s8 *b);
extern void Array_SortRecordsWithWorkspace(void *buf, void *base, s32 size, s32 n, s32 (*cmp)(s8 *, s8 *));
#pragma opt_strength_reduction off
#pragma opt_common_subs off
#pragma opt_lifetimes off
void Dir_SortPositionsByManhattanDistance(u8 *arr, s32 n, u8 *ref) {
    u8 buf[100];
    s32 i = 0;
    goto c1;
b1:
    arr[i * 2] = arr[i * 2] - ref[0];
    ((u8 *)((u8 *)arr + i * 2))[1] = ((u8 *)((u8 *)arr + i * 2))[1] - ref[1];
    i++;
c1:
    if (i < n) goto b1;
    Array_SortRecordsWithWorkspace(buf, arr, 2, n, Dir_CompareManhattanDistances);
    i = 0;
    goto c2;
b2:
    arr[i * 2] = ref[0] + arr[i * 2];
    ((u8 *)((u8 *)arr + i * 2))[1] = ref[1] + ((u8 *)((u8 *)arr + i * 2))[1];
    i++;
c2:
    if (i < n) goto b2;
}
