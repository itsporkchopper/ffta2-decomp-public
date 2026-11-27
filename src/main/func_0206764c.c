#include "types.h"
extern void Battle_RefreshCurrentUnitOrderStrip(s32);
extern void UnitSelection_WaitUntilIdle(u32);
void func_0206764c(u32 a)
{
    Battle_RefreshCurrentUnitOrderStrip(1);
    UnitSelection_WaitUntilIdle(a);
}
