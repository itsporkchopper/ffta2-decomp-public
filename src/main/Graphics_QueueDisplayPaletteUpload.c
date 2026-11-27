#include "types.h"
typedef struct { u16 a, b, c, d; } H;
extern void TransferQueue_Push(u32 a, u32 b, void *c, u32 d);
void *Graphics_QueueDisplayPaletteUpload(H *h)
{
    u32 u;
    u8 *p = (u8 *)h + h->c * 16;
    TransferQueue_Push(1, u, p, h->d << 4);
    return p;
}
