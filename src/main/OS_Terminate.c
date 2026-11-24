#include "types.h"
extern u32 OS_DisableInterrupts(void);
extern void OS_Halt(void);
void OS_Terminate(void) {
    for (;;) {
        OS_DisableInterrupts();
        OS_Halt();
    }
}
