#include "types.h"
typedef struct { u32 f0; u32 savedInterrupts; } CtrdgProcessorLockState;
extern void OS_UnlockCartridgeAlias(u32);
extern void OS_RestoreInterrupts(u32);
void CTRDGi_UnlockByProcessor(u32 a, CtrdgProcessorLockState *lockState) {
    if (lockState->f0 == 0) {
        OS_UnlockCartridgeAlias(a);
    }
    OS_RestoreInterrupts(lockState->savedInterrupts);
}
