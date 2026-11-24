#include "types.h"

extern u32 gOsArenaState;

extern u32 OS_GetInitArenaHi(u32);
extern u32 OS_GetInitArenaLo(u32);
extern void OS_SetArenaHi(u32, u32);
extern void OS_SetArenaLo(u32, u32);

void OS_InitArena(void)
{
    if (gOsArenaState != 0) {
        return;
    }
    gOsArenaState = 1;
    OS_SetArenaHi(0, OS_GetInitArenaHi(0));
    OS_SetArenaLo(0, OS_GetInitArenaLo(0));
    OS_SetArenaLo(2, 0);
    OS_SetArenaHi(2, 0);
    OS_SetArenaHi(3, OS_GetInitArenaHi(3));
    OS_SetArenaLo(3, OS_GetInitArenaLo(3));
    OS_SetArenaHi(4, OS_GetInitArenaHi(4));
    OS_SetArenaLo(4, OS_GetInitArenaLo(4));
    OS_SetArenaHi(5, OS_GetInitArenaHi(5));
    OS_SetArenaLo(5, OS_GetInitArenaLo(5));
    OS_SetArenaHi(6, OS_GetInitArenaHi(6));
    OS_SetArenaLo(6, OS_GetInitArenaLo(6));
}
