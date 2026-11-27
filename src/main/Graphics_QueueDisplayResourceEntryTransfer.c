#include "types.h"
typedef struct { u16 a; } H;
typedef struct { u16 p0, p1, a; } H2;
extern H2 *Graphics_GetDisplayResourceEntry(H *h, u32 i);
extern u32 Graphics_CalculateDisplayTextureBytes(void *h);
extern void TransferQueue_Push(u32 a, u32 b, void *c, u32 d);
void *Graphics_QueueDisplayResourceEntryTransfer(H *h, u32 i, u32 b)
{
    u8 *p = (u8 *)h + h->a * 16;
    H2 *q = Graphics_GetDisplayResourceEntry(h, i);
    p += q->a * 16;
    TransferQueue_Push(0, b, p, Graphics_CalculateDisplayTextureBytes(q));
    return p;
}
