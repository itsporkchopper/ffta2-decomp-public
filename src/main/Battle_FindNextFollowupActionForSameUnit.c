#include "types.h"

typedef struct UnitFollowupAction { struct UnitFollowupAction *next; u32 pad[3]; u32 reactingUnit; } UnitFollowupAction;

UnitFollowupAction *Battle_FindNextFollowupActionForSameUnit(UnitFollowupAction *followupAction)
{
    UnitFollowupAction *nextFollowupAction = followupAction->next;
    goto cond;
body:
    if (nextFollowupAction->reactingUnit == followupAction->reactingUnit) return nextFollowupAction;
    nextFollowupAction = nextFollowupAction->next;
cond:
    if (nextFollowupAction != 0) goto body;
    return 0;
}
