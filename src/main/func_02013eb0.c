#include "types.h"

typedef struct {
    u8 *buf;
    u32 size;
    u32 pos;
} OutBuf;

extern void func_02011e04(void *dst, const void *src, u32 n);

BOOL func_02013eb0(OutBuf *o, const void *src, u32 n)
{
    u32 pos = o->pos;
    if (pos + n > o->size) {
        n = o->size - pos;
    }
    func_02011e04(o->buf + pos, src, n);
    o->pos += n;
    return 1;
}
