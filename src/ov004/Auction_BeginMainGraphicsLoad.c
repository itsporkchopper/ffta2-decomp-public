#include "types.h"
typedef struct { u8 pad[0x18]; s32 f18, f1c, f20; } A24;
typedef struct { u8 pad[0x1c]; s32 f1c, f20; u32 f24 : 1; } A28;
typedef struct { A24 paletteRequest, characterRequest; A28 firstTilemapRequest, secondTilemapRequest; u8 pad[0x18]; s32 optionalTextObjectId; } G;
extern G *gAuction;
extern G *Mem_AllocFromHeap(u32, s32, u32, s32);
extern void MI_CpuFill8(void *, u32, u32);
extern void MenuGraphics_BeginResourceLoad(void *, s32, s32);
void Auction_BeginMainGraphicsLoad(s32 heapId)
{
    A24 *resourceRequest;
    A28 *tilemapRequest;
    gAuction = Mem_AllocFromHeap(heapId, 0xb4, 3, 1);
    MI_CpuFill8(gAuction, 0, 0xb4);
    gAuction->optionalTextObjectId = -1;
    resourceRequest = &gAuction->paletteRequest;
    MI_CpuFill8(resourceRequest, 0, 0x24);
    resourceRequest->f18 = -1;
    resourceRequest->f1c = 5;
    resourceRequest = &gAuction->characterRequest;
    MI_CpuFill8(resourceRequest, 0, 0x24);
    resourceRequest->f1c = -1;
    tilemapRequest = &gAuction->firstTilemapRequest;
    MI_CpuFill8(tilemapRequest, 0, 0x28);
    tilemapRequest->f1c = -1;
    tilemapRequest->f20 = 5;
    gAuction->firstTilemapRequest.f24 = 1;
    gAuction->firstTilemapRequest.f20 = heapId;
    tilemapRequest = &gAuction->secondTilemapRequest;
    MI_CpuFill8(tilemapRequest, 0, 0x28);
    tilemapRequest->f1c = -1;
    tilemapRequest->f20 = 5;
    gAuction->secondTilemapRequest.f24 = 1;
    gAuction->secondTilemapRequest.f20 = heapId;
    MenuGraphics_BeginResourceLoad(&gAuction->paletteRequest, 0x50, 2);
    MenuGraphics_BeginResourceLoad(&gAuction->characterRequest, 0x4f, 2);
    MenuGraphics_BeginResourceLoad(&gAuction->firstTilemapRequest, 0x53, 2);
    MenuGraphics_BeginResourceLoad(&gAuction->secondTilemapRequest, 0x53, 2);
}
