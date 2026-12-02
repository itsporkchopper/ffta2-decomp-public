#include "auction_state.h"
#include "save_data.h"
extern AuctionControl gAuction;
extern SaveAuctionState *Auction_GetSavedState(void);
extern void *Mem_AllocFromHeap(u32 heapId, u32 size, u32 unusedParameter, u32 fromFront);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void MenuGraphics_BeginResourceLoad(void *p, u32 a, u32 allocationCategory);
void Auction_BeginAuxGraphicsLoad(u32 heapId) {
    AuctionAuxGraphics *resourceRequest;
    if ((((u32)Auction_GetSavedState()->flagBytes[5] << 27) >> 31) != 0) return;
    gAuction.auxGraphics = Mem_AllocFromHeap(heapId, 0x6c, 3, 1);
    MI_CpuFill8(gAuction.auxGraphics, 0, 0x6c);
    resourceRequest = gAuction.auxGraphics;
    MI_CpuFill8(&resourceRequest->sprites, 0, 0x28);
    resourceRequest->sprites.textureOffset = -1;
    resourceRequest->sprites.heapId = 5;
    MenuGraphics_BeginResourceLoad(&gAuction.auxGraphics->sprites, 0x52, 2);
    resourceRequest = gAuction.auxGraphics;
    MI_CpuFill8(&resourceRequest->palette, 0, 0x24);
    resourceRequest->palette.paletteOffset = -1;
    resourceRequest->palette.heapId = 5;
    MenuGraphics_BeginResourceLoad(&gAuction.auxGraphics->palette, 0x51, 2);
}
