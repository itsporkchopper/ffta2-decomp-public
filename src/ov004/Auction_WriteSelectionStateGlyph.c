#include "auction_state.h"

typedef struct { u8 pad0[0x972]; s8 sel; u8 pad1[0x8d98-0x973]; s8 iconPaletteIndices[16]; } D;
extern AuctionControl gAuction;
extern u8 SaveData_GetByteVariable(u32 variableId);
extern u32 Auction_GetAssignmentGroupIndex(u32 areaId);
extern u32 Auction_GetAssignmentGroupFlagMaskOne(s32 assignmentGroupIndex);
extern void Auction_WriteFourTileGlyph(s32, s32, s32, s32, s32);

void Auction_WriteSelectionStateGlyph(void)
{
    if (Auction_GetAssignmentGroupFlagMaskOne(Auction_GetAssignmentGroupIndex(SaveData_GetByteVariable(0x16))) == 0) return;
    {
        AuctionControl *g = &gAuction;
        D *auctionState = (D *)g->runtime;
        s32 k = auctionState->sel;
        Auction_WriteFourTileGlyph((s32)g->mainGraphics->bg2Tilemap.tilemapData, 0, 3, k, auctionState->iconPaletteIndices[k]);
    }
}
