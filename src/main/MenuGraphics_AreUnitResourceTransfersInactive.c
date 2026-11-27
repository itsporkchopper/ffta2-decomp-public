#include "types.h"
extern u8 *gMenuGraphicsUnitResourceState;
typedef struct { u8 pad[0x14]; s32 f14; } H;
extern H gMenuGraphicsSubDisplayTransitionOffsetX;
typedef struct { u32 f0; void *k; u32 f8; u32 fc; } S;
extern u32 MenuGraphics_FindUnitResourceBufferIndex(void *k);
extern void TransferQueue_Push(s32 a, u32 b, void *c, u32 d);
extern s32 GraphicsTransferQueue_ContainsTransfer(void *a, u32 b);

s32 MenuGraphics_AreUnitResourceTransfersInactive(S *s)
{
    u32 off = MenuGraphics_FindUnitResourceBufferIndex(s->k) * 0x2f4;
    u8 *g = gMenuGraphicsUnitResourceState;
    u8 *p;
    p = g + 0x330;
    if (GraphicsTransferQueue_ContainsTransfer(g + 0x90 + off, s->f8) == 0) {
        if (GraphicsTransferQueue_ContainsTransfer(p + off, s->fc) == 0) return 1;
    }
    return 0;
}
