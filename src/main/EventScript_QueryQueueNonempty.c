#include "types.h"

extern s32 EventScript_IsQueueCountNonzero(void);

s32 EventScript_QueryQueueNonempty(void)
{
    return EventScript_IsQueueCountNonzero();
}
