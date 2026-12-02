#include "auction_data.h"
#include "world_map_state.h"
#pragma opt_lifetimes off

extern WorldMapState *gWorldMap;
extern s32 Auction_GetBidderListCount(void);
extern u32 Auction_GetAssignmentGroupIndex(u32 groupOrAssignmentSelector);
extern u32 EventScript_GetSavedEventState(void);
extern s32 SaveData_GetFlag(u16 flagId);
extern s32 WorldMap_IsAreaEntryEnabled(u32 areaEntryId);
extern s32 SaveData_GetByteVariable(u16 variableId);
extern u32 Rand_NextU32(u32 a);
extern void WorldMap_TryAddBidder(u32 bidderId);

void WorldMap_AddAuctionBidderCandidates(u32 groupSelector)
{
    s32 t;
    s32 candidateWeight;
    AuctionAssignmentGroupData *currentGroup;
    AuctionAssignmentGroupData *metadataRow;
    s32 assignedInRelatedGroup;
    s32 bidderId;
    s32 one;
    s32 candidatePassIndex;
    u32 savedEventState;
    if (Auction_GetBidderListCount() >= 6) return;
    currentGroup = Auction_GetAssignmentGroupData(Auction_GetAssignmentGroupIndex(groupSelector));
    savedEventState = EventScript_GetSavedEventState();
    candidatePassIndex = 0;
    goto pcond;
pbody:
    {
        bidderId = 0;
        one = 1;
        goto icond;
ibody:
        {
            metadataRow = (AuctionAssignmentGroupData *)Auction_GetBidderData(bidderId);
            t = 1;
            if (((AuctionBidderData *)metadataRow)->minEventState != 0 && ((AuctionBidderData *)metadataRow)->minEventState > savedEventState) t = 0;
            if (((AuctionBidderData *)metadataRow)->requiredFlagOffset != 0 && SaveData_GetFlag(((AuctionBidderData *)metadataRow)->requiredFlagOffset + 0x2e0) == 0) t = 0;
            if (((AuctionBidderData *)metadataRow)->requiredAreaId != 0 && WorldMap_IsAreaEntryEnabled(((AuctionBidderData *)metadataRow)->requiredAreaId) == 0) t = 0;
            if (((AuctionBidderData *)metadataRow)->minEventState == 0 && ((AuctionBidderData *)metadataRow)->requiredFlagOffset == 0 && ((AuctionBidderData *)metadataRow)->requiredAreaId == 0) t = 0;
            if (t == 0) goto inext;
            candidateWeight = 0;
            if (groupSelector == 2) candidateWeight = ((AuctionBidderData *)metadataRow)->chanceByKind[0];
            if (groupSelector == 5) candidateWeight = ((AuctionBidderData *)metadataRow)->chanceByKind[1];
            if (groupSelector == 9) candidateWeight = ((AuctionBidderData *)metadataRow)->chanceByKind[2];
            if (groupSelector == 10) candidateWeight = ((AuctionBidderData *)metadataRow)->chanceByKind[3];
            if (groupSelector == 0x11) candidateWeight = ((AuctionBidderData *)metadataRow)->chanceByKind[4];
            t = assignedInRelatedGroup = 0;
            goto rel1cond;
rel1body:
            {
                metadataRow = Auction_GetAssignmentGroupData(t);
                if (currentGroup->areaId == metadataRow->firstRelatedAreaId) {
                    if (metadataRow->linkedAreaIds[0] != 0 && bidderId == SaveData_GetByteVariable(metadataRow->linkedAreaIds[0] + 0xa9)) assignedInRelatedGroup = one;
                    if (metadataRow->linkedAreaIds[1] != 0 && bidderId == SaveData_GetByteVariable(metadataRow->linkedAreaIds[1] + 0xa9)) assignedInRelatedGroup = 1;
                    if (metadataRow->linkedAreaIds[2] != 0 && bidderId == SaveData_GetByteVariable(metadataRow->linkedAreaIds[2] + 0xa9)) assignedInRelatedGroup = 1;
                    if (metadataRow->linkedAreaIds[3] != 0 && bidderId == SaveData_GetByteVariable(metadataRow->linkedAreaIds[3] + 0xa9)) assignedInRelatedGroup = 1;
                    if (metadataRow->linkedAreaIds[4] != 0 && bidderId == SaveData_GetByteVariable(metadataRow->linkedAreaIds[4] + 0xa9)) assignedInRelatedGroup = 1;
                }
            }
            t++;
rel1cond:
            if (t < 8) goto rel1body;
            t = 0;
            goto rel2cond;
rel2body:
            {
                metadataRow = Auction_GetAssignmentGroupData(t);
                if (currentGroup->areaId == metadataRow->secondRelatedAreaId) {
                    if (metadataRow->linkedAreaIds[0] != 0 && bidderId == SaveData_GetByteVariable(metadataRow->linkedAreaIds[0] + 0xa9)) assignedInRelatedGroup = 1;
                    if (metadataRow->linkedAreaIds[1] != 0 && bidderId == SaveData_GetByteVariable(metadataRow->linkedAreaIds[1] + 0xa9)) assignedInRelatedGroup = 1;
                    if (metadataRow->linkedAreaIds[2] != 0 && bidderId == SaveData_GetByteVariable(metadataRow->linkedAreaIds[2] + 0xa9)) assignedInRelatedGroup = 1;
                    if (metadataRow->linkedAreaIds[3] != 0 && bidderId == SaveData_GetByteVariable(metadataRow->linkedAreaIds[3] + 0xa9)) assignedInRelatedGroup = 1;
                    if (metadataRow->linkedAreaIds[4] != 0 && bidderId == SaveData_GetByteVariable(metadataRow->linkedAreaIds[4] + 0xa9)) assignedInRelatedGroup = 1;
                }
            }
            t++;
rel2cond:
            if (t < 8) goto rel2body;
            if (assignedInRelatedGroup != 0) {
                candidateWeight += Auction_GetAssignmentCountWeights(gWorldMap->bidderAssignmentCounts[bidderId])->values[0];
            }
            if (candidatePassIndex == 5 && candidateWeight > 0) candidateWeight = 100;
            if (candidateWeight == 0) goto inext;
            if (Rand_NextU32(0) % 100 > (u32)candidateWeight) goto inext;
            WorldMap_TryAddBidder(bidderId);
            if (Auction_GetBidderListCount() == 6) return;
            if (gWorldMap->bidderCountLimit == Auction_GetBidderListCount()) return;
            if (Auction_GetBidderListCount() >= gWorldMap->bidderCountTarget) return;
inext:
            bidderId++;
        }
icond:
        if (bidderId < 0x20) goto ibody;
    }
    candidatePassIndex++;
pcond:
    if (candidatePassIndex < 6) goto pbody;
}
