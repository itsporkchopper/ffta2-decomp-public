#include "types.h"
typedef struct { u32 f0; u32 savedInterrupts; } CtrdgProcessorLockState;
extern u32 OS_DisableInterrupts(void);
extern u32 OS_ReadOwnerOfLockWord(void *);
extern u32 OS_TryLockCartridge(u32);
extern void OS_RestoreInterrupts(u32);
extern void WaitByLoop(u32);
void CTRDGi_LockByProcessor(u32 a, CtrdgProcessorLockState *lockState) {
    for (;;) {
        lockState->savedInterrupts = OS_DisableInterrupts();
        lockState->f0 = OS_ReadOwnerOfLockWord((void *)0x27fffe8) & 0x40;
        if (lockState->f0 != 0) return;
        if (OS_TryLockCartridge(a) == 0) return;
        OS_RestoreInterrupts(lockState->savedInterrupts);
        WaitByLoop(1);
    }
}
