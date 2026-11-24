#include "types.h"

extern void func_02008b18(void);
extern void OS_Halt(void);

void OSi_IdleThreadProc(void)
{
    func_02008b18();
    for (;;) {
        OS_Halt();
    }
}
