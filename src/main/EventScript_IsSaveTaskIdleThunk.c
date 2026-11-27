#include "types.h"

extern void EventScript_IsSaveTaskIdle(void);

void EventScript_IsSaveTaskIdleThunk(void)
{
    EventScript_IsSaveTaskIdle();
}
