#include "types.h"

extern s32 EventScript_GetQueueCount(void);

s32 func_0208a340(void)
{
    return EventScript_GetQueueCount() != 0;
}
