#include "types.h"
typedef struct { u16 a, b, c, d; } H;
extern void TransferQueue_Push(u32 a, u32 b, void *c, u32 d);
void *Graphics_QueueDisplayTextureUpload(H *h)
{
    u32 u;
    u8 *p = (u8 *)h + h->a * 16;
    TransferQueue_Push(0, u, p, h->b << 4);
    return p;
}
