#include "types.h"

typedef struct { u8 pad[8]; u32 workBuffer; } SystemWorkBufferView;
extern SystemWorkBufferView gSystemAgbCartridgeCompatibilityFlag;
extern void Mem_Free(u32 ptr);
extern void OS_ReleaseLockID(u32 a);

void SaveMenu_ReleaseWorkBufferAndBackupLock(u16 *backupLockIdAddress)
{
    if (gSystemAgbCartridgeCompatibilityFlag.workBuffer != 0) {
        Mem_Free(gSystemAgbCartridgeCompatibilityFlag.workBuffer);
        gSystemAgbCartridgeCompatibilityFlag.workBuffer = 0;
    }
    OS_ReleaseLockID(*backupLockIdAddress);
    *backupLockIdAddress = 0;
}
