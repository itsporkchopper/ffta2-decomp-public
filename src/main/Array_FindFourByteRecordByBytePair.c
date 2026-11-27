#include "types.h"
typedef struct { u8 a, b, c, d; } E;
E *Array_FindFourByteRecordByBytePair(E *e, s32 n, u32 a, u32 b)
{
    s32 i = 0;
    goto cond;
body:
    if (e->a == a && e->b == b) return e;
    i++;
    e++;
cond:
    if (i < n) goto body;
    return 0;
}
