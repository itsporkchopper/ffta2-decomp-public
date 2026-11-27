#include "types.h"

extern u32 data_02125fdc;
extern u32 SaveMenu_InitializeBackupStorage(void);
extern void System_UpdateAgbCartridgeCompatibilityFlag(void);

void System_InitializeBackupAndCartridgeState(void)
{
    data_02125fdc = SaveMenu_InitializeBackupStorage();
    System_UpdateAgbCartridgeCompatibilityFlag();
}
