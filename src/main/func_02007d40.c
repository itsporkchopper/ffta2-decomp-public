#include "types.h"

extern struct { u32 w0; u32 w4; } data_0211ec20;

extern u32 OS_GetInitArenaHi(u32);
extern u32 OS_GetInitArenaLo(u32);
extern void OS_SetArenaHi(u32, u32);
extern void OS_SetArenaLo(u32, u32);
extern u32 OS_GetConsoleType(void);
extern void func_02008304(u32);
extern void func_0200830c(u32);

void func_02007d40(void)
{
    OS_SetArenaHi(2, OS_GetInitArenaHi(2));
    OS_SetArenaLo(2, OS_GetInitArenaLo(2));
    if (data_0211ec20.w4 != 0) {
        if ((OS_GetConsoleType() & 3) != 1) {
            return;
        }
    }
    func_02008304(0x200002b);
    func_0200830c(0x23e0021);
}
