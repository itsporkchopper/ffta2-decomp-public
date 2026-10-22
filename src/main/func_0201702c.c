#include "types.h"

typedef struct {
    u8 pad0[4];
    u8 n;
    u8 d[1];
} Dec;

s32 func_0201702c(Dec *a, s32 idx)
{
    u8 *b = a->d;
    u8 *p, *end;

    p = b + idx;
    if (b[idx] > 5) {
        return 1;
    }
    if (b[idx] < 5) {
        return -1;
    }
    p++;
    end = b + a->n;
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
