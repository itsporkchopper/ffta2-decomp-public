#include "auction_state.h"
extern AuctionControl gAuction;
extern void *Mem_AllocFromHeap(u32, s32, u32, s32);
extern void MI_CpuFill8(void *, u32, u32);
extern void MenuGraphics_BeginResourceLoad(void *, s32, s32);
void Auction_BeginMainGraphicsLoad(s32 heapId)
{
    MenuGraphicsPaletteResource *paletteRequest;
    MenuGraphicsCharacterResource *characterRequest;
    MenuGraphicsTilemapResource *tilemapRequest;
    gAuction.mainGraphics = Mem_AllocFromHeap(heapId, 0xb4, 3, 1);
    MI_CpuFill8(gAuction.mainGraphics, 0, 0xb4);
    gAuction.mainGraphics->recordTextObjectId = -1;
    paletteRequest = &gAuction.mainGraphics->palette;
    MI_CpuFill8(paletteRequest, 0, 0x24);
    paletteRequest->paletteOffset = -1;
    paletteRequest->heapId = 5;
    characterRequest = &gAuction.mainGraphics->characters;
    MI_CpuFill8(characterRequest, 0, 0x24);
    characterRequest->characterOffset = -1;
    tilemapRequest = &gAuction.mainGraphics->bg0Tilemap;
    MI_CpuFill8(tilemapRequest, 0, 0x28);
    tilemapRequest->screenOffset = -1;
    tilemapRequest->heapId = 5;
    gAuction.mainGraphics->bg0Tilemap.useHeapId = 1;
    gAuction.mainGraphics->bg0Tilemap.heapId = heapId;
    tilemapRequest = &gAuction.mainGraphics->bg2Tilemap;
    MI_CpuFill8(tilemapRequest, 0, 0x28);
    tilemapRequest->screenOffset = -1;
    tilemapRequest->heapId = 5;
    gAuction.mainGraphics->bg2Tilemap.useHeapId = 1;
    gAuction.mainGraphics->bg2Tilemap.heapId = heapId;
    MenuGraphics_BeginResourceLoad(&gAuction.mainGraphics->palette, 0x50, 2);
    MenuGraphics_BeginResourceLoad(&gAuction.mainGraphics->characters, 0x4f, 2);
    MenuGraphics_BeginResourceLoad(&gAuction.mainGraphics->bg0Tilemap, 0x53, 2);
    MenuGraphics_BeginResourceLoad(&gAuction.mainGraphics->bg2Tilemap, 0x53, 2);
}
