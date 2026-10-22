#include "types.h"

typedef struct {
    u8 *buf;
    u32 size;
    u32 pos;
} OutBuf;

extern BOOL func_02013eb0(OutBuf *o, const void *src, u32 n);
extern u32 func_0201368c(void *cb, OutBuf *o, const char *fmt, void *ap);

u32 func_02013ef4(u8 *buf, u32 size, const char *fmt, void *ap)
{
    OutBuf o;
    u32 n;
    o.buf = buf;
    o.size = size;
    o.pos = 0;
    n = func_0201368c(func_02013eb0, &o, fmt, ap);
    if (buf == 0) {
        return n;
    }
    if (n < size) {
        buf[n] = 0;
        return n;
    }
    if (size != 0) {
        (buf + size)[-1] = 0;
    }
    return n;
}
