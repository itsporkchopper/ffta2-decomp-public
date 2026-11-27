#include "types.h"
#pragma opt_lifetimes off

typedef struct WorldMapBidderListLimitsAccess { u8 pad[0x88ac]; s32 bidderCountTarget; s32 bidderCountLimit; } WorldMapBidderListLimitsAccess;
typedef struct WorldMapBidderCandidateMetadataAccess { u16 minimumSavedEventState,prerequisiteFlagIndex; u8 requiredAreaEntryId,group2Weight,group5Weight,group9Weight,group10Weight,group17Weight; u8 rest[38]; } WorldMapBidderCandidateMetadataAccess;
typedef struct WorldMapAuctionGroupMetadataAccess { u8 groupSelector; u8 pad1[7]; u8 assignmentSlot0,assignmentSlot1,assignmentSlot2,assignmentSlot3,assignmentSlot4,firstRelatedGroupSelector,secondRelatedGroupSelector,padf; } WorldMapAuctionGroupMetadataAccess;
extern u8 *gWorldMap;
extern s32 Auction_GetBidderListCount(void);
extern WorldMapAuctionGroupMetadataAccess *Auction_GetAssignmentGroupData(u32 assignmentGroupIndex);
extern u32 Auction_GetAssignmentGroupIndex(u32 groupOrAssignmentSelector);
extern u32 EventScript_GetSavedEventState(void);
extern WorldMapBidderCandidateMetadataAccess *Auction_GetBidderData(u32 bidderId);
extern s32 SaveData_GetFlag(u16 flagId);
extern s32 WorldMap_IsAreaEntryEnabled(u32 areaEntryId);
extern s32 SaveData_GetByteVariable(u16 variableId);
extern u8 *Auction_GetAssignmentCountWeights(u32 assignmentCount);
extern u32 Rand_NextU32(u32 a);
extern void WorldMap_TryAddBidder(u32 bidderId);

void WorldMap_AddAuctionBidderCandidates(u32 groupSelector)
{
    s32 t;
    s32 candidateWeight;
    WorldMapAuctionGroupMetadataAccess *currentGroup;
    WorldMapAuctionGroupMetadataAccess *metadataRow;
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
            metadataRow = (WorldMapAuctionGroupMetadataAccess *)Auction_GetBidderData(bidderId);
            t = 1;
            if (((WorldMapBidderCandidateMetadataAccess *)metadataRow)->minimumSavedEventState != 0 && ((WorldMapBidderCandidateMetadataAccess *)metadataRow)->minimumSavedEventState > savedEventState) t = 0;
            if (((WorldMapBidderCandidateMetadataAccess *)metadataRow)->prerequisiteFlagIndex != 0 && SaveData_GetFlag(((WorldMapBidderCandidateMetadataAccess *)metadataRow)->prerequisiteFlagIndex + 0x2e0) == 0) t = 0;
            if (((WorldMapBidderCandidateMetadataAccess *)metadataRow)->requiredAreaEntryId != 0 && WorldMap_IsAreaEntryEnabled(((WorldMapBidderCandidateMetadataAccess *)metadataRow)->requiredAreaEntryId) == 0) t = 0;
            if (((WorldMapBidderCandidateMetadataAccess *)metadataRow)->minimumSavedEventState == 0 && ((WorldMapBidderCandidateMetadataAccess *)metadataRow)->prerequisiteFlagIndex == 0 && ((WorldMapBidderCandidateMetadataAccess *)metadataRow)->requiredAreaEntryId == 0) t = 0;
            if (t == 0) goto inext;
            candidateWeight = 0;
            if (groupSelector == 2) candidateWeight = ((WorldMapBidderCandidateMetadataAccess *)metadataRow)->group2Weight;
            if (groupSelector == 5) candidateWeight = ((WorldMapBidderCandidateMetadataAccess *)metadataRow)->group5Weight;
            if (groupSelector == 9) candidateWeight = ((WorldMapBidderCandidateMetadataAccess *)metadataRow)->group9Weight;
            if (groupSelector == 10) candidateWeight = ((WorldMapBidderCandidateMetadataAccess *)metadataRow)->group10Weight;
            if (groupSelector == 0x11) candidateWeight = ((WorldMapBidderCandidateMetadataAccess *)metadataRow)->group17Weight;
            t = assignedInRelatedGroup = 0;
            goto rel1cond;
rel1body:
            {
                metadataRow = Auction_GetAssignmentGroupData(t);
                if (currentGroup->groupSelector == metadataRow->firstRelatedGroupSelector) {
                    if (metadataRow->assignmentSlot0 != 0 && bidderId == SaveData_GetByteVariable(metadataRow->assignmentSlot0 + 0xa9)) assignedInRelatedGroup = one;
                    if (metadataRow->assignmentSlot1 != 0 && bidderId == SaveData_GetByteVariable(metadataRow->assignmentSlot1 + 0xa9)) assignedInRelatedGroup = 1;
                    if (metadataRow->assignmentSlot2 != 0 && bidderId == SaveData_GetByteVariable(metadataRow->assignmentSlot2 + 0xa9)) assignedInRelatedGroup = 1;
                    if (metadataRow->assignmentSlot3 != 0 && bidderId == SaveData_GetByteVariable(metadataRow->assignmentSlot3 + 0xa9)) assignedInRelatedGroup = 1;
                    if (metadataRow->assignmentSlot4 != 0 && bidderId == SaveData_GetByteVariable(metadataRow->assignmentSlot4 + 0xa9)) assignedInRelatedGroup = 1;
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
                if (currentGroup->groupSelector == metadataRow->secondRelatedGroupSelector) {
                    if (metadataRow->assignmentSlot0 != 0 && bidderId == SaveData_GetByteVariable(metadataRow->assignmentSlot0 + 0xa9)) assignedInRelatedGroup = 1;
                    if (metadataRow->assignmentSlot1 != 0 && bidderId == SaveData_GetByteVariable(metadataRow->assignmentSlot1 + 0xa9)) assignedInRelatedGroup = 1;
                    if (metadataRow->assignmentSlot2 != 0 && bidderId == SaveData_GetByteVariable(metadataRow->assignmentSlot2 + 0xa9)) assignedInRelatedGroup = 1;
                    if (metadataRow->assignmentSlot3 != 0 && bidderId == SaveData_GetByteVariable(metadataRow->assignmentSlot3 + 0xa9)) assignedInRelatedGroup = 1;
                    if (metadataRow->assignmentSlot4 != 0 && bidderId == SaveData_GetByteVariable(metadataRow->assignmentSlot4 + 0xa9)) assignedInRelatedGroup = 1;
                }
            }
            t++;
rel2cond:
            if (t < 8) goto rel2body;
            if (assignedInRelatedGroup != 0) {
                candidateWeight += *Auction_GetAssignmentCountWeights(*(gWorldMap + bidderId + 0x888a));
            }
            if (candidatePassIndex == 5 && candidateWeight > 0) candidateWeight = 100;
            if (candidateWeight == 0) goto inext;
            if (Rand_NextU32(0) % 100 > (u32)candidateWeight) goto inext;
            WorldMap_TryAddBidder(bidderId);
            if (Auction_GetBidderListCount() == 6) return;
            if (((WorldMapBidderListLimitsAccess *)gWorldMap)->bidderCountLimit == Auction_GetBidderListCount()) return;
            if (Auction_GetBidderListCount() >= ((WorldMapBidderListLimitsAccess *)gWorldMap)->bidderCountTarget) return;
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
