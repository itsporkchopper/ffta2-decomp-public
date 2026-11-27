#include "types.h"
#pragma opt_lifetimes off

typedef struct { u8 pad[0xc]; void (*cb)(s32); } O;
extern u8 *gAuctionSub;
extern const u8 gItemIconTextureNameStorage[];
extern u8 *Auction_GetSavedState(void);
extern s32 AuctionSub_GetCurrentAssignmentGroupFlagMaskOne(void);
extern u8 *Mem_AllocFromHeap(s32, s32, s32, s32);
extern s32 ItemIcon_StartTextureRead(u8 *, s32);
extern s32 ItemIcon_PollLoads(void);
extern void Graphics_ConvertIndexedImageToTiles(u8 *, u8 *, s32, s32, s32, s32, s32);
extern void ItemIcon_StartPaletteLoad(s32);
extern u32 ItemIcon_CreateTextureStrip(const u8 *, s32, s32);
extern s32 UiResource_AreLoadsComplete(void);
extern void ItemIcon_UnloadSlot(s32);
extern void memcpy(u8 *, u8 *, s32);
extern void Mem_Free(u8 *);

#pragma opt_strength_reduction off
void AuctionSub_LoadItemPreviewGraphics(O *obj)
{
    u8 tmp[0x80];
    s32 i;
    s32 r;
    s32 n;
    u8 *p8 = Auction_GetSavedState();
    u8 *buf;

    if (!AuctionSub_GetCurrentAssignmentGroupFlagMaskOne()) return;
    buf = Mem_AllocFromHeap(6, 0x200, 3, 1);
    n = 0;
    i = n;
    goto cond;
body:
    {
        u8 *q = p8 + *(s32 *)(gAuctionSub + 0x3e8) * 5;
        s32 id = ((s8 *)(q + 0x74))[i];
        if (id == 0) goto done;
        r = ItemIcon_StartTextureRead(tmp, *(u16 *)(p8 + id * 2 + 0x2c));
        w1: if (ItemIcon_PollLoads() == 0) { obj->cb(1); goto w1; }
        *(gAuctionSub + n + 0x154) = r + 0xd;
        r = 0;
        Graphics_ConvertIndexedImageToTiles(buf + n * 128, tmp, 0, 3, 0x10, 0x10, r);
        n++;
        i++;
    }
cond:
    if (i < 5) goto body;
done:
    r = ItemIcon_StartTextureRead(gAuctionSub + 0x400, *(u16 *)(p8 + *(s32 *)(gAuctionSub + 0x3e8) * 2 + 0x5c));
    ItemIcon_StartPaletteLoad(5);
    w2: if (ItemIcon_PollLoads() == 0) { obj->cb(1); goto w2; }
    *(u32 *)(gAuctionSub + 0x3fc) = ItemIcon_CreateTextureStrip(gItemIconTextureNameStorage, 1, 3);
    *(s32 *)(gAuctionSub + 0x480) = r;
    w3: if (UiResource_AreLoadsComplete() == 0) { obj->cb(1); goto w3; }
    ItemIcon_UnloadSlot(3);
    memcpy(*(u8 **)(gAuctionSub + 0xa8) + 0x6000, buf, 0x200);
    Mem_Free(buf);
}
