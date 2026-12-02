#include "types.h"

extern s32 EventScript_IsSaveTaskIdle(void);

s32 EventScript_IsSaveTaskIdleThunk(void)
{
    return EventScript_IsSaveTaskIdle();
}
