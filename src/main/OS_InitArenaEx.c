#include "types.h"

extern struct { u32 w0; u32 w4; } gOsArenaState;

extern u32 OS_GetInitArenaHi(u32);
extern u32 OS_GetInitArenaLo(u32);
extern void OS_SetArenaHi(u32, u32);
extern void OS_SetArenaLo(u32, u32);
extern u32 OS_GetConsoleType(void);
extern void OS_SetProtectionRegion1(u32);
extern void OS_SetProtectionRegion2(u32);

void OS_InitArenaEx(void)
{
    OS_SetArenaHi(2, OS_GetInitArenaHi(2));
    OS_SetArenaLo(2, OS_GetInitArenaLo(2));
    if (gOsArenaState.w4 != 0) {
        if ((OS_GetConsoleType() & 3) != 1) {
            return;
        }
    }
    OS_SetProtectionRegion1(0x200002b);
    OS_SetProtectionRegion2(0x23e0021);
}
