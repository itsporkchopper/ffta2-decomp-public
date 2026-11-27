#include "types.h"

extern void EventScript_IsQueueCountNonzero(void);

void EventScript_QueryQueueNonempty(void)
{
    EventScript_IsQueueCountNonzero();
}
