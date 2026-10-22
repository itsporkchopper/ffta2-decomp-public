#include "types.h"

typedef struct C {
    u8 pad0[0x14];
    u32 lo;
    u32 hi;
    u32 fill;
    u8 buf[0x40];
} C;

extern void (*data_0211b9b0)(C *, u8 *, u32);
extern void func_02009650(u8 *, u8 *, u32);

void func_0200ce9c(C *c, u8 *data, u32 len)
{
    u8 *buf = c->buf;
    u32 lo;
    u32 fill;

    if (len == 0) {
        return;
    }
    lo = c->lo + (len << 3);
    if (lo < c->lo) {
        c->hi = c->hi + 1;
    }
    c->hi = c->hi + (len >> 29);
    c->lo = lo;
    fill = c->fill;
    if (fill != 0) {
        if (fill + len >= 0x40) {
            u32 k = 0x40 - fill;
            func_02009650(data, buf + fill, k);
            len -= k;
            data += k;
            data_0211b9b0(c, buf, 0x40);
            c->fill = 0;
        } else {
            func_02009650(data, buf + fill, len);
            c->fill += len;
            return;
        }
    }
    if (len >= 0x40) {
        u32 n = len & ~0x3f;
        len -= n;
        if (((u32)data & 3) == 0) {
            data_0211b9b0(c, data, n);
            data += n;
        } else {
            do {
                func_02009650(data, buf, 0x40);
                data += 0x40;
                data_0211b9b0(c, buf, 0x40);
                n -= 0x40;
            } while ((s32)n > 0);
        }
    }
    c->fill = len;
    if (len != 0) {
        func_02009650(data, buf, len);
    }
}
