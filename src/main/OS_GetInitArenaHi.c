#include "types.h"

extern struct { u32 w0; u32 w4; } gOsArenaState;

extern u32 OS_GetConsoleType(void);
extern u8 gOsIrqHandlerTable[];
extern char abs_00001000[];
extern char abs_00000400[];
extern char abs_027e1380[];

u32 OS_GetInitArenaHi(u32 n)
{
    switch (n) {
    case 0:
        return 0x23e0000;
    case 2:
        if (gOsArenaState.w4 == 0 || (OS_GetConsoleType() & 3) == 1) {
            return 0;
        }
        return 0x2700000;
    case 3:
        return 0x2000000;
    case 4: {
        u32 irq = (u32)gOsIrqHandlerTable + 0x3f80 - (s32)abs_00000400;
        u32 sys;
        if ((s32)abs_00001000 == 0) {
            sys = (u32)gOsIrqHandlerTable;
            if (sys < (u32)abs_027e1380) {
                sys = (u32)abs_027e1380;
            }
        } else if ((s32)abs_00001000 < 0) {
            sys = (u32)abs_027e1380 - (s32)abs_00001000;
        } else {
            sys = irq - (s32)abs_00001000;
        }
        return sys;
    }
    case 5:
        return 0x27ff680;
    case 6:
        return 0x37f8000;
    }
    return 0;
}
