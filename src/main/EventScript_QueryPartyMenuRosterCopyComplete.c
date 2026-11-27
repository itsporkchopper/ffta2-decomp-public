#include "types.h"
extern s32 EventScript_GetPartyMenuRosterCopyComplete(void);
s32 EventScript_QueryPartyMenuRosterCopyComplete(void)
{
    return EventScript_GetPartyMenuRosterCopyComplete() != 0;
}
