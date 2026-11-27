#include "types.h"

extern u32 gSystemBackupInitializationResultStorage;
extern u32 SaveMenu_InitializeBackupStorage(void);
extern void System_UpdateAgbCartridgeCompatibilityFlag(void);

void System_InitializeBackupAndCartridgeState(void)
{
    gSystemBackupInitializationResultStorage = SaveMenu_InitializeBackupStorage();
    System_UpdateAgbCartridgeCompatibilityFlag();
}
