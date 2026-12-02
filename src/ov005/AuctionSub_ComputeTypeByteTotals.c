#include "auction_data.h"

extern u32 EventScript_GetSavedEventState(void);
extern s32 WorldMap_IsAreaEntryEnabled(s32);

#define APPLY(k) \
    if (assignmentGroup->linkedAreaIds[k] != 0 && WorldMap_IsAreaEntryEnabled(assignmentGroup->linkedAreaIds[k]) != 0) { \
        AuctionGroupRecord *t = &groupRecords[assignmentGroup->linkedAreaIds[k]]; \
        *typeByte3Total += t->typeBytes[3]; \
        *typeByte2Total += t->typeBytes[2]; \
        *typeByte1Total += t->typeBytes[1]; \
        *typeByte0Total += t->typeBytes[0]; \
    }

void AuctionSub_ComputeTypeByteTotals(s32 areaId, u8 *typeByte3Total, u8 *typeByte2Total, u8 *typeByte1Total, u8 *typeByte0Total)
{
    AuctionGroupRecord *groupRecords;
    u32 savedEventState;
    s32 i;
    AuctionAssignmentGroupData *assignmentGroup;
    s32 ok;
    *typeByte3Total = 0;
    *typeByte2Total = 0;
    *typeByte1Total = 0;
    *typeByte0Total = 0;
    groupRecords = Auction_GetGroupRecord(0);
    savedEventState = EventScript_GetSavedEventState();
    i = 0;
    goto cond;
body:
    {
        assignmentGroup = Auction_GetAssignmentGroupData(i);
        if (assignmentGroup->areaId != areaId) goto next;
        ok = 0;
        if (assignmentGroup->minEventState != 0) {
            if (savedEventState >= assignmentGroup->minEventState) ok = 1;
        }
        if (assignmentGroup->requiredAreaId != 0) {
            if (WorldMap_IsAreaEntryEnabled(assignmentGroup->requiredAreaId) != 0) ok = 1;
        }
        if (ok == 0) return;
        APPLY(0)
        APPLY(1)
        APPLY(2)
        APPLY(3)
        return;
    }
next:
    i++;
cond:
    if (i < 8) goto body;
}
