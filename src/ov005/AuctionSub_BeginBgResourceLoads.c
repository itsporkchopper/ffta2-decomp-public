#include "auction_sub_state.h"

extern AuctionSubState *gAuctionSub;
extern void MI_CpuFill8(void *, u32, u32);
extern void MenuGraphics_BeginResourceLoad(void *, s32, s32);

void AuctionSub_BeginBgResourceLoads(s32 x)
{
    MenuGraphicsPaletteResource *p;
    MenuGraphicsCharacterResource *r;
    MenuGraphicsTilemapResource *q;

    p = &gAuctionSub->bgPalette;
    MI_CpuFill8(p, 0, 0x24);
    p->paletteOffset = -1;
    p->heapId = 5;
    p = &gAuctionSub->bgPaletteAlt;
    MI_CpuFill8(p, 0, 0x24);
    p->paletteOffset = -1;
    p->heapId = 5;
    gAuctionSub->bgPalette.flags |= 1;
    gAuctionSub->bgPalette.heapId = x;
    gAuctionSub->bgPaletteAlt.flags |= 1;
    gAuctionSub->bgPaletteAlt.heapId = x;
    r = &gAuctionSub->bgCharacters;
    MI_CpuFill8(r, 0, 0x24);
    r->characterOffset = -1;
    q = &gAuctionSub->bg0Tilemap;
    MI_CpuFill8(q, 0, 0x28);
    q->screenOffset = -1;
    q->heapId = 5;
    gAuctionSub->bg0Tilemap.useHeapId = 1;
    gAuctionSub->bg0Tilemap.heapId = x;
    q = &gAuctionSub->bg2Tilemap;
    MI_CpuFill8(q, 0, 0x28);
    q->screenOffset = -1;
    q->heapId = 5;
    gAuctionSub->bg2Tilemap.useHeapId = 1;
    gAuctionSub->bg2Tilemap.heapId = x;
    q = &gAuctionSub->bg2DetailTilemap;
    MI_CpuFill8(q, 0, 0x28);
    q->screenOffset = -1;
    q->heapId = 5;
    gAuctionSub->bg2DetailTilemap.useHeapId = 1;
    gAuctionSub->bg2DetailTilemap.heapId = x;
    q = &gAuctionSub->bg0TilemapAlt;
    MI_CpuFill8(q, 0, 0x28);
    q->screenOffset = -1;
    q->heapId = 5;
    gAuctionSub->bg0TilemapAlt.useHeapId = 1;
    gAuctionSub->bg0TilemapAlt.heapId = x;
    MenuGraphics_BeginResourceLoad(&gAuctionSub->bgPalette, 0x50, 2);
    MenuGraphics_BeginResourceLoad(&gAuctionSub->bgPaletteAlt, 0x57, 2);
    MenuGraphics_BeginResourceLoad(&gAuctionSub->bgCharacters, 0x4f, 2);
    MenuGraphics_BeginResourceLoad(&gAuctionSub->bg0Tilemap, 0x54, 2);
    MenuGraphics_BeginResourceLoad(&gAuctionSub->bg2Tilemap, 0x55, 2);
    MenuGraphics_BeginResourceLoad(&gAuctionSub->bg2DetailTilemap, 0x56, 2);
    MenuGraphics_BeginResourceLoad(&gAuctionSub->bg0TilemapAlt, 0x53, 2);
}
