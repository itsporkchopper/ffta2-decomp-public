#include "types.h"
extern void Battle_RefreshCurrentUnitOrderStrip(s32);
extern void UnitSelection_WaitUntilIdle(u32);
void Battle_RefreshUnitOrderStripAndWait(u32 taskContext)
{
    Battle_RefreshCurrentUnitOrderStrip(1);
    UnitSelection_WaitUntilIdle(taskContext);
}
