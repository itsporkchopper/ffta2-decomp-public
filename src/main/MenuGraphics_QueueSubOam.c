#include "types.h"
extern u8 gSubOamBuffer[];
extern void TransferQueue_Push(u32 a, u32 b, void *c, u32 d);
void MenuGraphics_QueueSubOam(void)
{
    TransferQueue_Push(0x22, 0, gSubOamBuffer, 0x400);
}
