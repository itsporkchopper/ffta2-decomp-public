#include "types.h"

typedef struct {
    u8 pad0[2];
    s16 exp;
    u8 n;
    u8 d[1];
} Dec;

void func_02017098(Dec *a, s32 idx)
{
    u8 *b = a->d;
    u8 *p = b + idx - 1;
    u8 z = 0;

  L:
    {
        if (*p < 9) {
            *p = *p + 1;
            return;
        }
        if (p == b) {
            *p = 1;
            a->exp = a->exp + 1;
            return;
        }
        *p-- = z;
        goto L;
    }
}
