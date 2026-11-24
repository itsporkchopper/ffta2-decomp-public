#include "types.h"
typedef struct { u16 a, b, n, m; } H;
extern s32 TransferQueue_Push(u32, u32, void *, u32);
void *func_0203c24c(H *h, u32 x)
{
    void *r;
    if (h->n == 0) return 0;
    r = (u8 *)h + h->n * 16;
    if (TransferQueue_Push(1, x, r, h->m * 16) == 0) r = 0;
    return r;
}
