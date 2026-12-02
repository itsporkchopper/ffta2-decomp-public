#include "auction_sub_state.h"
#include "save_data.h"

extern AuctionSubState *gAuctionSub;
extern struct { s8 value; } gAuctionOutcomeSequencePending;

extern SaveAuctionState *Auction_GetSavedState(void);
extern s32 SaveData_GetByteVariable(s32);
extern u32 Auction_TestMappedAssignmentGroupFlag(u32 groupOrAssignmentSelector);
extern s32 Auction_GetAssignedBidder(s32);
extern void AuctionSub_DeactivateMatchingSprites(s32);
extern void AuctionSub_DestroyRecordedTextObjects(s32);
extern void AuctionSub_AddDetailValueSprites(void);
extern void AuctionSub_WriteDetailByteTotals(void *);
extern s32 AuctionSub_CreatePositionedText(s32, s32, s32);
extern s32 AuctionSub_CreateTextWithCentering(s32, s32, s32, s32);
extern void AuctionSub_CopyFirstDetailRowTileBits(void *, s32);
extern void AuctionSub_FillDetailRowTiles(void *, s32);
extern s32 AuctionSub_GetCurrentAssignmentGroupFlagMaskOne(void);
extern void AuctionSub_UpdateDetailRowPalettes(s32);
extern void AuctionSub_Write2x3TilePattern(void *, s32, s32, s32);
extern void AuctionSub_Write2x2TilePattern(void *, s32, s32, s32, s32);
extern void MenuGraphics_QueueSubBgTilemap(void *, s32);
extern void MenuGraphics_QueueSubBgTilemapUpdate(void *, s32);

#define PUSH(r) do { \
    AuctionSubState *gg = gAuctionSub; \
    s32 nn = gg->recordedTextObjectCount; \
    *(volatile s32 *)&gg->recordedTextObjectCount = (s32)(nn + 1u); \
    gAuctionSub->recordedTextObjectIds[nn] = (r); \
} while (0)

#pragma opt_lifetimes off
#pragma opt_strength_reduction off
void AuctionSub_RebuildDetailDisplay(s32 detailMode, s32 destroyAll, s32 forceBidderCheck)
{
    AuctionSubState *state;
    u8 *bg0TilemapData;
    MenuGraphicsTilemapResource *bg2Resource;
    u32 mappedGroupFlag;
    s32 i;
    s32 gridX;
    s32 lineupEntry;
    s32 rowTileOffset;
    s32 messageSelector;
    s32 patternKind;
    s32 flagMaskOne;
    u16 *bg2TilemapData;
    SaveAuctionState *savedState;

    savedState = Auction_GetSavedState();
    mappedGroupFlag = Auction_TestMappedAssignmentGroupFlag(SaveData_GetByteVariable(0x16));
    AuctionSub_DeactivateMatchingSprites(1);
    AuctionSub_DestroyRecordedTextObjects(destroyAll);
    state = gAuctionSub;
    bg0TilemapData = state->bg0Tilemap.tilemapData;
    if (detailMode == 0) {
        bg2Resource = &state->bg2Tilemap;
    } else {
        AuctionSub_AddDetailValueSprites();
        bg2Resource = &gAuctionSub->bg2DetailTilemap;
    }
    bg2TilemapData = (u16 *)bg2Resource->tilemapData;
    if (destroyAll != 0) AuctionSub_WriteDetailByteTotals(bg2TilemapData);
    if (destroyAll != 0) {
        s32 textObjectId = AuctionSub_CreatePositionedText(0x3e91, 2, 3);
        PUSH(textObjectId);
    }
    if (destroyAll != 0) {
        messageSelector = 0;
        lineupEntry = SaveData_GetByteVariable(0x16);
        switch (lineupEntry) {
        case 2: messageSelector = 0x3ea3; break;
        case 5: messageSelector = 0x3ea4; break;
        case 9: messageSelector = 0x3ea5; break;
        case 10: messageSelector = 0x3ea6; break;
        case 0x11: messageSelector = 0x3ea7; break;
        }
        if (messageSelector != 0) {
            s32 textObjectId = AuctionSub_CreateTextWithCentering(messageSelector, 0, 0, 1);
            PUSH(textObjectId);
        }
    }
    if (destroyAll != 0) {
        i = 1;
        goto e1;
    d1:
        AuctionSub_CopyFirstDetailRowTileBits(bg0TilemapData, i);
        i++;
    e1:
        if (i < 4) goto d1;
        state = gAuctionSub;
        i = 0;
        goto e2;
    d2:
        if (((s8 (*)[5])savedState->groupLineupAreaIds)[state->assignmentGroupIndex][i] == 0) goto e3;
        i++;
    e2:
        if (i < 5) goto d2;
        goto e3;
    d3:
        AuctionSub_FillDetailRowTiles(bg0TilemapData, i);
        i++;
    e3:
        if (i < 4) goto d3;
    }
    flagMaskOne = AuctionSub_GetCurrentAssignmentGroupFlagMaskOne();
    i = 0;
    if (flagMaskOne == 0) {
        i = 0;
        goto c1;
    b1:
                *(u16 *)((u8 *)bg2TilemapData + (i + 0xa2) * 2) = (i + 0x210) | 0x5000;
                *(u16 *)((u8 *)bg2TilemapData + (i + 0xc2) * 2) = (i + 0x230) | 0x5000;
        i++;
    c1:
        if (i < 8) goto b1;
        i = 0;
        goto c2;
    b2:
                *(u16 *)((u8 *)bg2TilemapData + (i + 0xb1) * 2) = (i + 0x258) | 0x5000;
                *(u16 *)((u8 *)bg2TilemapData + (i + 0xd1) * 2) = (i + 0x278) | 0x5000;
        i++;
    c2:
        if (i < 8) goto b2;
    } else {
        i = 0;
        goto c3;
    b3:
                *(u16 *)((u8 *)bg2TilemapData + (i + 0xa2) * 2) = (i + 0x250) | 0x5000;
                *(u16 *)((u8 *)bg2TilemapData + (i + 0xc2) * 2) = (i + 0x270) | 0x5000;
        i++;
    c3:
        if (i < 8) goto b3;
        i = 0;
        goto c4;
    b4:
                *(u16 *)((u8 *)bg2TilemapData + (i + 0xb1) * 2) = (i + 0x218) | 0x5000;
                *(u16 *)((u8 *)bg2TilemapData + (i + 0xd1) * 2) = (i + 0x238) | 0x5000;
        i++;
    c4:
        if (i < 8) goto b4;
    }
    AuctionSub_UpdateDetailRowPalettes(forceBidderCheck);
    patternKind = -1;
    i = 0;
    goto c5;
b5:
    {
        s32 textObjectId;
        lineupEntry = ((s8 (*)[5])savedState->groupLineupAreaIds)[gAuctionSub->assignmentGroupIndex][i];
        if (lineupEntry == 0) goto out5;
        if (flagMaskOne == 0) {
            messageSelector = lineupEntry + 0xfa0;
            gridX = 3;
        } else {
            messageSelector = savedState->areaLotItemIds[lineupEntry] + 0x2f8 + 0x2800;
            gridX = 5;
        }
        rowTileOffset = i * 4;
        textObjectId = AuctionSub_CreatePositionedText(messageSelector, gridX, rowTileOffset + 7);
        PUSH(textObjectId);
        {
            s32 assignedBidder = Auction_GetAssignedBidder(lineupEntry);
            if (assignedBidder == 0x20 || (flagMaskOne != 0 && mappedGroupFlag == 0)) {
                messageSelector = 0x32e8;
                AuctionSub_Write2x3TilePattern(bg2TilemapData, 0, rowTileOffset + 7, 0);
            } else {
                messageSelector = assignedBidder + 0x2c8 + 0x3000;
                AuctionSub_Write2x3TilePattern(bg2TilemapData, 0, rowTileOffset + 7, patternKind);
            }
        }
        if (flagMaskOne != 0) {
            AuctionSub_Write2x3TilePattern(bg2TilemapData, 0, (s32)((u32)i << 2) + 7, 0);
            AuctionSub_Write2x2TilePattern(bg2TilemapData, 3, (s32)((u32)i << 2) + 7, i, gAuctionSub->itemIconPaletteIndices[i]);
        }
        if (detailMode == 0) {
            if (flagMaskOne != 0) {
                messageSelector = 0x3ea2;
                if (gAuctionOutcomeSequencePending.value != 0 && mappedGroupFlag == 0 && ((u32)(savedState->flagBytes[0] << 31) >> 31)) goto have;
                if (gAuctionSub->detailRowMarked[i] != 0 && mappedGroupFlag == 0 && ((u32)(savedState->flagBytes[0] << 31) >> 31)) goto have;
                {
                    s32 assignedBidder = savedState->areaResultBidderIds[lineupEntry];
                    if (((u32)(savedState->flagBytes[0] << 31) >> 31) == 0) assignedBidder = Auction_GetAssignedBidder(lineupEntry);
                    if (assignedBidder == 0x20) messageSelector = 0x32e8;
                    else messageSelector = assignedBidder + 0x2c8 + 0x3000;
                }
            }
        have:
            textObjectId = AuctionSub_CreateTextWithCentering(messageSelector, 0x13, rowTileOffset + 7, 0);
            PUSH(textObjectId);
        }
    }
    i++;
c5:
    if (i < 5) goto b5;
out5:
    goto c6;
b6:
    AuctionSub_Write2x3TilePattern(bg2TilemapData, 0, i * 4 + 7, -1);
    i++;
c6:
    if (i < 4) goto b6;
    if (bg2Resource->tilemapByteCount == 0) {
        MenuGraphics_QueueSubBgTilemap(bg2Resource, 2);
    } else {
        MenuGraphics_QueueSubBgTilemapUpdate(bg2Resource, 2);
    }
    if (gAuctionSub->bg0Tilemap.tilemapByteCount == 0) {
        MenuGraphics_QueueSubBgTilemap(&gAuctionSub->bg0Tilemap, 0);
    } else {
        MenuGraphics_QueueSubBgTilemapUpdate(&gAuctionSub->bg0Tilemap, 0);
    }
}
