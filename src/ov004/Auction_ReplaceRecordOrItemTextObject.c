#include "auction_state.h"
#include "save_data.h"
extern AuctionControl gAuction;
extern void Obj_DestroyById(void *p);
extern u8 SaveData_GetByteVariable(u32 variableId);
extern u32 Auction_GetAssignmentGroupIndex(u32 areaId);
extern SaveAuctionState *Auction_GetSavedState(void);
extern u32 Auction_GetAssignmentGroupFlagMaskOne(s32 assignmentGroupIndex);
extern u32 Auction_CreateTextObject(u32 messageSelector, u32 gridX, u32 gridY);
void Auction_ReplaceRecordOrItemTextObject(s32 areaId) {
    u32 assignmentGroupIndex;
    SaveAuctionState *savedState;
    u32 messageSelector;
    u32 gridX;
    if (areaId == 0) return;
    if (gAuction.mainGraphics->recordTextObjectId != -1) {
        Obj_DestroyById(&gAuction.mainGraphics->recordTextObjectId);
    }
    assignmentGroupIndex = Auction_GetAssignmentGroupIndex(SaveData_GetByteVariable(0x16));
    savedState = Auction_GetSavedState();
    if (Auction_GetAssignmentGroupFlagMaskOne(assignmentGroupIndex) == 0) {
        messageSelector = areaId + 0xfa0;
        gridX = 1;
    } else {
        messageSelector = savedState->areaLotItemIds[areaId] + 0x2f8 + 0x2800;
        gridX = 3;
    }
    gAuction.mainGraphics->recordTextObjectId = Auction_CreateTextObject(messageSelector, gridX, 3);
}
