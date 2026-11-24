#include "types.h"

extern struct { u32 w0; u32 w4; } gOsArenaState;

void OS_DisableMainExArena(void)
{
    gOsArenaState.w4 = 0;
}
