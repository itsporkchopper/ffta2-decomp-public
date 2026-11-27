#include "types.h"
extern u8 *gMenuGraphicsUnitResourceState;
typedef struct { u8 pad[0x14]; s32 f14; } H;
extern H gMenuGraphicsSubDisplayTransitionOffsetX;
typedef struct { u32 f0; void *k; u32 f8; u32 fc; } S;
extern u32 MenuGraphics_FindUnitResourceBufferIndex(void *k);
extern void TransferQueue_Push(s32 a, u32 b, void *c, u32 d);
extern s32 GraphicsTransferQueue_ContainsTransfer(void *a, u32 b);

void MenuGraphics_QueueUnitResourceTransfers(S *s)
{
    u32 off = MenuGraphics_FindUnitResourceBufferIndex(s->k) * 0x2f4;
    u8 *g = gMenuGraphicsUnitResourceState;
    u8 *p = g + 0x330;
    u8 *q = g + 0x90;
    if (gMenuGraphicsSubDisplayTransitionOffsetX.f14 == 10) return;
    TransferQueue_Push(0x23, s->f8, q + off, 0x280);
    TransferQueue_Push(0x1e, s->fc, p + off, 0x20);
}
