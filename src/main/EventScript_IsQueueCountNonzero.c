#include "types.h"

extern s32 EventScript_GetQueueCount(void);

s32 EventScript_IsQueueCountNonzero(void)
{
    return EventScript_GetQueueCount() != 0;
}
