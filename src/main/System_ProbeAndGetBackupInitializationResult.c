#include "types.h"

extern s32 gSystemBackupInitializationResultStorage;
extern s32 SaveMenu_ProbeBackupCapacity(u16 *p);
extern void OS_ReleaseLockID(u32 a);

s32 System_ProbeAndGetBackupInitializationResult(void)
{
    u16 v;
    if (gSystemBackupInitializationResultStorage == 0) {
        if (SaveMenu_ProbeBackupCapacity(&v) < 0) {
            gSystemBackupInitializationResultStorage = 1;
        }
        OS_ReleaseLockID(v);
        v = 0;
    }
    return gSystemBackupInitializationResultStorage;
}
