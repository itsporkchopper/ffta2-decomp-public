#include "types.h"

extern u32 gSystemBackupInitializationResultStorage;

void System_SetBackupInitializationResult(u32 a)
{
    gSystemBackupInitializationResultStorage = a;
}
