#include "types.h"

extern u32 data_02125fdc;
extern u32 SaveMenu_InitializeBackupStorage(void);
extern void func_0201e490(void);

void System_InitializeBackupAndCartridgeState(void)
{
    data_02125fdc = SaveMenu_InitializeBackupStorage();
    func_0201e490();
}
