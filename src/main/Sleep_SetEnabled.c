#include "types.h"
extern u32 gSleepEnableAndPauseRequestState;
void Sleep_SetEnabled(u32 a)
{
    gSleepEnableAndPauseRequestState = a;
}
