#include "types.h"

typedef struct {
    u32 w0, w4;
    u32 w8, wc;
    s32 *buf;
    s32 size;
    s32 first;
    s32 count;
} Q;

extern u32 func_02008b2c(void);
extern void func_02008b40(u32);
extern void func_020072d4(void *);
extern void func_02007324(void *);

u32 func_0200781c(Q *q, s32 *out, u32 block)
{
    u32 s = func_02008b2c();

    while (q->count == 0) {
        if (!(block & 1)) {
            func_02008b40(s);
            return 0;
        }
        func_020072d4(&q->w8);
    }
    if (out != 0) {
        *out = q->buf[q->first];
    }
    q->first = (q->first + 1) % q->size;
    q->count--;
    func_02007324(q);
    func_02008b40(s);
    return 1;
}
