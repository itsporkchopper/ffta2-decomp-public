#include "types.h"
extern s32 EventScript_GetPartyMenuRosterCopyComplete(void);
s32 func_02113acc(void)
{
    return EventScript_GetPartyMenuRosterCopyComplete() != 0;
}
