#include "types.h"

typedef struct {
    u8 *buf;
    u32 size;
    u32 pos;
} OutBuf;

extern void memcpy(void *dst, const void *src, u32 n);

BOOL MslPrintf_WriteString(OutBuf *o, const void *src, u32 n)
{
    u32 pos = o->pos;
    if (pos + n > o->size) {
        n = o->size - pos;
    }
    memcpy(o->buf + pos, src, n);
    o->pos += n;
    return 1;
}
