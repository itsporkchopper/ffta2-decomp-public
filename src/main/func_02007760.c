#include "types.h"

typedef struct {
    u32 w0, w4, w8, wc;
    void *buf;
    s32 size;
    s32 first;
    s32 count;
} Q;

void func_02007760(Q *q, void *buf, s32 size)
{
    q->w4 = 0;
    q->w0 = 0;
    q->wc = 0;
    q->w8 = 0;
    q->buf = buf;
    q->size = size;
    q->first = 0;
    q->count = 0;
}
