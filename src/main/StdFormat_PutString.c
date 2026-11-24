#include "types.h"

typedef struct Buf {
    u32 n;
    u8 *p;
} Buf;

void StdFormat_PutString(Buf *b, s8 *src, s32 len)
{
    u32 i;
    u32 n;
    if (len <= 0) return;
    i = 0;
    n = b->n;
    if (n > len) n = len;
    for (; i < n; i++) {
        b->p[i] = src[i];
    }
    b->n -= n;
    b->p += len;
}
