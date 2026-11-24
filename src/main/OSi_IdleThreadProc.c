#include "types.h"

extern void OS_EnableInterrupts(void);
extern void OS_Halt(void);

void OSi_IdleThreadProc(void)
{
    OS_EnableInterrupts();
    for (;;) {
        OS_Halt();
    }
}
