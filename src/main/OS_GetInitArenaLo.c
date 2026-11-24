#include "types.h"

extern struct { u32 w0; u32 w4; } gOsArenaState;

extern u32 OS_GetConsoleType(void);

u32 OS_GetInitArenaLo(u32 n)
{
    switch (n) {
    case 0:
        return 0x2143e20;
    case 2:
        if (gOsArenaState.w4 == 0 || (OS_GetConsoleType() & 3) == 1) {
            return 0;
        }
        return 0x23e0000;
    case 3:
        return 0x1fffda0;
    case 4:
        return 0x27e1380;
    case 5:
        return 0x27ff000;
    case 6:
        return 0x37f8000;
    }
    return 0;
}
