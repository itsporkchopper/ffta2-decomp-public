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

u32 func_020078c0(Q *q, s32 msg, u32 block)
{
    u32 s = func_02008b2c();

    while (q->size <= q->count) {
        if (!(block & 1)) {
            func_02008b40(s);
            return 0;
        }
        func_020072d4(q);
    }
    q->first = (q->first + q->size - 1) % q->size;
    q->buf[q->first] = msg;
    q->count++;
    func_02007324(&q->w8);
    func_02008b40(s);
    return 1;
}
