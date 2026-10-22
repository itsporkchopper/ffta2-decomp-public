#include "types.h"

typedef struct {
    u8 pad0[4];
    u8 n;
    u8 d[1];
} Dec;

s32 func_0201702c(Dec *a, s32 idx)
{
    u8 *p, *end;

    if (a->d[idx] > 5) {
        return 1;
    }
    if (a->d[idx] < 5) {
        return -1;
    }
    p = &a->d[idx] + 1;
    end = a->d + a->n;
    while (p < end) {
        if (*p != 0) {
            return 1;
        }
        p++;
    }
    if (a->d[idx - 1] & 1) {
        return 1;
    }
    return -1;
}
