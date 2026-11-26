#include "types.h"

typedef struct { u8 pad0[0x48]; u8 f48[0x14]; u8 *p5c; u8 pad70[0x20]; u8 *p80; } G;
extern G *gAuctionSub;
extern void memcpy(u8 *, u8 *, s32);
extern void MenuGraphics_QueueSubBgPaletteUpdate(u8 *);

void AuctionSub_CopyIndexedTransferBlock(s32 i)
{
    G *g = gAuctionSub;
    memcpy(g->p5c + 0x160, g->p80 + i * 32, 0x20);
    MenuGraphics_QueueSubBgPaletteUpdate(gAuctionSub->f48);
}
