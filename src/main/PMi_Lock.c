#include "types.h"

typedef struct {
    u8 pad[0x18];
    u32 locked;
} PowerManagementState;

extern PowerManagementState gPowerManagementState;
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);

u32 PMi_Lock(void)
{
    u32 savedInterrupts = OS_DisableInterrupts();
    if (gPowerManagementState.locked != 0) {
        OS_RestoreInterrupts(savedInterrupts);
        return 0;
    }
    gPowerManagementState.locked = 1;
    OS_RestoreInterrupts(savedInterrupts);
    return 1;
}
