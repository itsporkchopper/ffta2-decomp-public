#include "auction_data.h"
#pragma opt_lifetimes off
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
#pragma opt_common_subs off
#include "save_data.h"

extern SaveAuctionState *Auction_GetSavedState(void);
extern u32 Auction_TestMappedAssignmentGroupFlag(u32 groupOrAssignmentSelector);
extern u32 EventScript_GetSavedEventState(void);
extern s32 Auction_GetAssignmentGroupIndex(u32);
extern s32 WorldMap_IsAreaEntryEnabled(s32);

void WorldMap_RefreshAuctionLineup(u32 assignmentSelector)
{
    u32 a = assignmentSelector;
    s32 assignmentGroupIndex;
    AuctionAssignmentGroupData *assignmentGroup;
    u32 savedEventState;
    SaveAuctionState *savedState;
    s32 i;
    s32 j;
    s32 z;

    savedState = Auction_GetSavedState();
    if (Auction_TestMappedAssignmentGroupFlag(assignmentSelector) != 0) return;
    savedEventState = EventScript_GetSavedEventState();
    assignmentGroupIndex = Auction_GetAssignmentGroupIndex(assignmentSelector);
    i = 0;
    goto c4;
b4:
    a = 0;
    assignmentGroup = Auction_GetAssignmentGroupData(i);
    if (i == assignmentGroupIndex) {
        if (assignmentGroup->minEventState != 0) {
            if (savedEventState >= assignmentGroup->minEventState) a = 1;
        }
        if (assignmentGroup->requiredAreaId != 0) {
            if (WorldMap_IsAreaEntryEnabled(assignmentGroup->requiredAreaId) != 0) a = 1;
        }
        if (a != 0) {
            z = 0;
            j = 0;
            goto c3;
        b3:
            savedState->groupLineupAreaIds[i][j] = z;
            j++;
        c3:
            if (j < 5) goto b3;
            a = 0;
            if (assignmentGroup->linkedAreaIds[0] != 0) {
                if (WorldMap_IsAreaEntryEnabled(assignmentGroup->linkedAreaIds[0]) != 0) {
                    savedState->groupLineupAreaIds[i][0] = assignmentGroup->linkedAreaIds[0];
                    a++;
                }
            }
            if (assignmentGroup->linkedAreaIds[1] != 0) {
                if (WorldMap_IsAreaEntryEnabled(assignmentGroup->linkedAreaIds[1]) != 0) {
                    savedState->groupLineupAreaIds[i][a] = assignmentGroup->linkedAreaIds[1];
                    a++;
                }
            }
            if (assignmentGroup->linkedAreaIds[2] != 0) {
                if (WorldMap_IsAreaEntryEnabled(assignmentGroup->linkedAreaIds[2]) != 0) {
                    savedState->groupLineupAreaIds[i][a] = assignmentGroup->linkedAreaIds[2];
                    a++;
                }
            }
            if (assignmentGroup->linkedAreaIds[3] != 0) {
                if (WorldMap_IsAreaEntryEnabled(assignmentGroup->linkedAreaIds[3]) != 0) {
                    savedState->groupLineupAreaIds[i][a] = assignmentGroup->linkedAreaIds[3];
                }
            }
        }
    }
    i++;
c4:
    if (i < 8) goto b4;
}
