#include "auction_state.h"
#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
#include "save_data.h"
typedef struct {
    s32 p0, p4, p8;
    void (*yieldCallback)(s32);
} AuctionTaskYieldView;

extern AuctionControl gAuction;
extern SaveAuctionState *Auction_GetSavedState(void);
extern s32 Auction_GetAssignmentGroupFlagMaskOne(s32);
extern u8 *Mem_AllocFromHeap(s32, s32, s32, s32);
extern s32 ItemIcon_StartTextureRead(void *, u32);
extern s32 ItemIcon_PollLoads(void);
extern void Graphics_ConvertIndexedImageToTiles(void *, void *, s32, s32, s32, s32, s32);
extern void memcpy(void *, void *, s32);
extern void Mem_Free(void *);
extern u8 *data_ov004_0213e0c8_p;

void Auction_LoadItemIconTileGraphics(AuctionTaskYieldView *task, s32 assignmentGroupIndex)
{
    s32 inputIndex;
    s32 paletteIndex;
    s32 iconIndex;
    SaveAuctionState *savedState;
    u8 *stagingBuffer;
    u8 iconPixels[0x80];
    savedState = Auction_GetSavedState();
    if (Auction_GetAssignmentGroupFlagMaskOne(assignmentGroupIndex) == 0) return;
    stagingBuffer = Mem_AllocFromHeap(6, 0x200, 3, 1);
    iconIndex = 0;
    inputIndex = iconIndex;
    goto c;
b:
    {
        s8 *indexedConfig = savedState->groupLineupAreaIds[assignmentGroupIndex];
        s32 itemIndex = indexedConfig[inputIndex];
        if (itemIndex == 0) goto done;
        paletteIndex = ItemIcon_StartTextureRead(iconPixels, savedState->areaLotItemIds[itemIndex]);
w:
        if (ItemIcon_PollLoads() == 0) {
            task->yieldCallback(1);
            goto w;
        }
        ((u8 *)gAuction.runtime + iconIndex)[0x8d98] = paletteIndex + 0xd;
        Graphics_ConvertIndexedImageToTiles(stagingBuffer + iconIndex * 0x80, iconPixels, 0, 3, 0x10, 0x10, 0);
        iconIndex++;
        inputIndex++;
    }
c:
    if (inputIndex < 5) goto b;
done:
    memcpy(gAuction.mainGraphics->characters.characterData + 0x6000, stagingBuffer, 0x200);
    Mem_Free(stagingBuffer);
}
