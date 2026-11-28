#include "types.h"

typedef struct {
    s32 result;
    u8 tailStorage[4];
} SystemBackupInitializationState;

SystemBackupInitializationState gSystemBackupInitializationResultStorage = {0};

extern s32 SaveMenu_InitializeBackupStorage(void);
extern void System_UpdateAgbCartridgeCompatibilityFlag(void);

void System_InitializeBackupAndCartridgeState(void)
{
    gSystemBackupInitializationResultStorage.result = SaveMenu_InitializeBackupStorage();
    System_UpdateAgbCartridgeCompatibilityFlag();
}

extern s32 SaveMenu_ProbeBackupCapacity(u16 *);
extern void OS_ReleaseLockID(u32);

s32 System_ProbeAndGetBackupInitializationResult(void)
{
    u16 lockId;
    if (gSystemBackupInitializationResultStorage.result == 0) {
        if (SaveMenu_ProbeBackupCapacity(&lockId) < 0) {
            gSystemBackupInitializationResultStorage.result = 1;
        }
        OS_ReleaseLockID(lockId);
        lockId = 0;
    }
    return gSystemBackupInitializationResultStorage.result;
}

void System_SetBackupInitializationResult(u32 result)
{
    gSystemBackupInitializationResultStorage.result = (s32)result;
}
