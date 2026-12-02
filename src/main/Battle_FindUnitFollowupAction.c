#include "types.h"

typedef struct N { struct N *next; u32 pad[1]; struct N *followupActionHead; u32 pad2; u32 reactingUnit; } N;

N *Battle_FindUnitFollowupAction(N *stateChangeAndFollowupContext, u32 unit)
{
    N *followupAction = stateChangeAndFollowupContext->followupActionHead;
    goto cond;
body:
    if (followupAction->reactingUnit == unit) return followupAction;
    followupAction = followupAction->next;
cond:
    if (followupAction != 0) goto body;
    return 0;
}
