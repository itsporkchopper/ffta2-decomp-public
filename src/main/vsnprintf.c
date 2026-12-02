#include "types.h"

typedef struct {
    u8 *buf;
    u32 size;
    u32 pos;
} OutBuf;

extern BOOL MslPrintf_WriteString(OutBuf *o, const void *src, u32 n);
extern u32 MslPrintf_FormatOutput(void *writeProc, OutBuf *ctx, const char *fmt, void *arg);

u32 vsnprintf(u8 *buf, u32 size, const char *fmt, void *ap)
{
    OutBuf o;
    u32 n;
    o.buf = buf;
    o.size = size;
    o.pos = 0;
    n = MslPrintf_FormatOutput(MslPrintf_WriteString, &o, fmt, ap);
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
