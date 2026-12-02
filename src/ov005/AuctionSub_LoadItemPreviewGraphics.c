#include "auction_sub_state.h"
#pragma opt_lifetimes off
#include "save_data.h"
typedef struct { u8 pad[0xc]; void (*yieldCallback)(s32); } AuctionSubTaskView;
extern AuctionSubState *gAuctionSub;
extern const u8 gItemIconTextureNameStorage[];
extern SaveAuctionState *Auction_GetSavedState(void);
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
void AuctionSub_LoadItemPreviewGraphics(AuctionSubTaskView *task)
{
    u8 iconPixels[0x80];
    s32 i;
    s32 r;
    s32 iconIndex;
    SaveAuctionState *savedState = Auction_GetSavedState();
    u8 *stagingBuffer;

    if (!AuctionSub_GetCurrentAssignmentGroupFlagMaskOne()) return;
    stagingBuffer = Mem_AllocFromHeap(6, 0x200, 3, 1);
    iconIndex = 0;
    i = iconIndex;
    goto cond;
body:
    {
        u8 *groupLineupBytes = (u8 *)savedState + gAuctionSub->assignmentGroupIndex * sizeof(savedState->groupLineupAreaIds[0]);
        s32 itemIndex = ((s8 *)((SaveAuctionState *)groupLineupBytes)->groupLineupAreaIds)[i]; /* groupLineupAreaIds[assignmentGroupIndex][i] */
        if (itemIndex == 0) goto done;
        r = ItemIcon_StartTextureRead(iconPixels, savedState->areaLotItemIds[itemIndex]);
        w1: if (ItemIcon_PollLoads() == 0) { task->yieldCallback(1); goto w1; }
        gAuctionSub->itemIconPaletteIndices[iconIndex] = r + 0xd;
        r = 0;
        Graphics_ConvertIndexedImageToTiles(stagingBuffer + iconIndex * 128, iconPixels, 0, 3, 0x10, 0x10, r);
        iconIndex++;
        i++;
    }
cond:
    if (i < 5) goto body;
done:
    r = ItemIcon_StartTextureRead(gAuctionSub->itemIconPixels, savedState->groupRewardItemIds[gAuctionSub->assignmentGroupIndex]);
    ItemIcon_StartPaletteLoad(5);
    w2: if (ItemIcon_PollLoads() == 0) { task->yieldCallback(1); goto w2; }
    gAuctionSub->itemPreviewTexture = ItemIcon_CreateTextureStrip(gItemIconTextureNameStorage, 1, 3);
    gAuctionSub->itemIconPaletteIndex = r;
    w3: if (UiResource_AreLoadsComplete() == 0) { task->yieldCallback(1); goto w3; }
    ItemIcon_UnloadSlot(3);
    memcpy(gAuctionSub->bgCharacters.characterData + 0x6000, stagingBuffer, 0x200);
    Mem_Free(stagingBuffer);
}
