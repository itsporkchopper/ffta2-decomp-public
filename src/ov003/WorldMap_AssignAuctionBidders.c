#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_loop_invariants off

typedef struct WorldMapAuctionAssignmentSaveAccess { u8 pad[0x9c]; u8 f0 : 1; u8 f1 : 1; u8 f2 : 1; u8 f3 : 1; u8 f4 : 1; u8 f5 : 1; } WorldMapAuctionAssignmentSaveAccess;
typedef struct WorldMapBidderSlotWeightsAccess { u8 pad[0xd]; u8 slotWeights[20]; } WorldMapBidderSlotWeightsAccess;
extern u8 *gWorldMap;
extern u8 gAuctionFirstBidderId[];
extern WorldMapAuctionAssignmentSaveAccess *Auction_GetSavedState(void);
extern u8 *Auction_GetAssignmentGroupData(u32 a);
extern u8 *Auction_GetAssignmentCountWeights(u32 a);
extern WorldMapBidderSlotWeightsAccess *Auction_GetBidderData(u32 a);
extern void WorldMap_BuildAuctionBidderList(s32 a, s32 b, u32 c);
extern s32 Auction_GetBidderListCount(void);
extern u32 Rand_NextU32(u32 a);
extern void Auction_SetAssignedBidder(s32 a, u32 b);
extern u32 Auction_GetAssignmentGroupIndex(u32 a);
extern s32 Auction_GetAssignmentGroupFlagMaskOne(u32 a);
extern s32 Auction_GetAssignedBidder(u32 a);
extern void SaveData_SetFlag(u32 a, u32 b);

void WorldMap_AssignAuctionBidders(void)
{
    s32 passIndex;
    s32 assignmentSlot;
    s32 selectionWeight;
    s32 candidateIndex;
    u32 bidderId;
    s32 t;
    WorldMapBidderSlotWeightsAccess *bidderWeights;
    u8 *groupFlags;
    s32 neg;
    u8 *row;
    s32 j;
    s32 selectedBidderId;
    WorldMapAuctionAssignmentSaveAccess *auctionSave;
    s32 i;
    auctionSave = Auction_GetSavedState();
    i = 0;
    goto icond;
ibody:
    j = 0;
    neg = -1;
    goto jcond;
jbody:
    row = (u8 *)auctionSave + i * 5;
    assignmentSlot = (s8)(row + j)[0x74];
    if (assignmentSlot == 0) goto inext;
    switch (Auction_GetAssignmentGroupData(i)[0]) {
    case 2:
        if (auctionSave->f1 != 0) goto jnext;
        break;
    case 5:
        if (auctionSave->f2 != 0) goto jnext;
        break;
    case 9:
        if (auctionSave->f3 != 0) goto jnext;
        break;
    case 10:
        if (auctionSave->f4 != 0) goto jnext;
        break;
    case 0x11:
        if (auctionSave->f5 == 0) break;
        goto jnext;
    }
    selectedBidderId = neg;
    WorldMap_BuildAuctionBidderList(assignmentSlot, i, Auction_GetAssignmentGroupData(i)[0]);
    passIndex = 0;
    goto pcond;
pbody:
    candidateIndex = 0;
    goto scond;
sbody:
    bidderId = gAuctionFirstBidderId[candidateIndex];
    if (passIndex == 5) {
        selectedBidderId = bidderId;
        goto sdone;
    }
    selectionWeight = Auction_GetAssignmentCountWeights(*(gWorldMap + bidderId + 0x888a))[1];
    bidderWeights = Auction_GetBidderData(bidderId);
    switch (assignmentSlot) {
    case 1: selectionWeight += bidderWeights->slotWeights[0]; break;
    case 2: selectionWeight += bidderWeights->slotWeights[1]; break;
    case 3: selectionWeight += bidderWeights->slotWeights[2]; break;
    case 4: selectionWeight += bidderWeights->slotWeights[3]; break;
    case 5: selectionWeight += bidderWeights->slotWeights[4]; break;
    case 6: selectionWeight += bidderWeights->slotWeights[5]; break;
    case 7: selectionWeight += bidderWeights->slotWeights[6]; break;
    case 8: selectionWeight += bidderWeights->slotWeights[7]; break;
    case 9: selectionWeight += bidderWeights->slotWeights[8]; break;
    case 10: selectionWeight += bidderWeights->slotWeights[9]; break;
    case 11: selectionWeight += bidderWeights->slotWeights[10]; break;
    case 12: selectionWeight += bidderWeights->slotWeights[11]; break;
    case 13: selectionWeight += bidderWeights->slotWeights[12]; break;
    case 14: selectionWeight += bidderWeights->slotWeights[13]; break;
    case 15: selectionWeight += bidderWeights->slotWeights[14]; break;
    case 16: selectionWeight += bidderWeights->slotWeights[15]; break;
    case 17: selectionWeight += bidderWeights->slotWeights[16]; break;
    case 18: selectionWeight += bidderWeights->slotWeights[17]; break;
    case 19: selectionWeight += bidderWeights->slotWeights[18]; break;
    case 20: selectionWeight += bidderWeights->slotWeights[19]; break;
    }
    if (selectionWeight > 99) selectionWeight = 99;
    if (selectionWeight != 0) {
        if (Rand_NextU32(0) % 100 <= (u32)selectionWeight) {
            selectedBidderId = bidderId;
            goto sdone;
        }
    }
    candidateIndex++;
scond:
    if (candidateIndex < Auction_GetBidderListCount()) goto sbody;
sdone:
    if (selectedBidderId >= 0) goto pdone;
    passIndex++;
pcond:
    if (passIndex < 6) goto pbody;
pdone:
    if (selectedBidderId >= 0) Auction_SetAssignedBidder(assignmentSlot, selectedBidderId & 0xff);
jnext:
    j++;
jcond:
    if (j < 5) goto jbody;
inext:
    i++;
icond:
    if (i < 8) goto ibody;
    j = 0;
    goto c1;
b1:
    groupFlags = (u8 *)auctionSave + 0x6c;
    t = groupFlags[j];
    if (t & 2) groupFlags[j] = t | 1;
    j++;
c1:
    if (j < 8) goto b1;
    t = 0;
    if (Auction_GetAssignmentGroupFlagMaskOne(Auction_GetAssignmentGroupIndex(0xa)) == 0) {
        if (Auction_GetAssignedBidder(0xa) == 0x20) t = 1;
        if (Auction_GetAssignedBidder(0xb) == 0x20) t = 1;
        if (Auction_GetAssignedBidder(0xc) == 0x20) t = 1;
        if (Auction_GetAssignedBidder(0xe) == 0x20) t = 1;
        if (t != 0) {
            SaveData_SetFlag(0x6df, 1);
            SaveData_SetFlag(0x799, 1);
            SaveData_SetFlag(0x79a, 1);
        }
    }
    if (Auction_GetAssignmentGroupFlagMaskOne(Auction_GetAssignmentGroupIndex(0x11)) == 0) {
        if (Auction_GetAssignedBidder(0xd) == 0x20) t = 1;
        if (Auction_GetAssignedBidder(0x11) == 0x20) t = 1;
        if (Auction_GetAssignedBidder(0x12) == 0x20) t = 1;
        if (Auction_GetAssignedBidder(0x13) == 0x20) t = 1;
        if (t != 0) {
            SaveData_SetFlag(0x6df, 1);
            SaveData_SetFlag(0x799, 1);
            SaveData_SetFlag(0x79a, 1);
        }
    }
    j = 0;
    goto c2;
b2:
    groupFlags = (u8 *)auctionSave + 0x6c;
    t = groupFlags[j];
    if (t & 2) groupFlags[j] = t & ~1;
    j++;
c2:
    if (j < 8) goto b2;
}
