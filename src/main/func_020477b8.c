#include "types.h"
extern void UnitSelection_WaitUntilIdle(void *a);
extern void func_020477d4(void);
void func_020477b8(void *a)
{
    UnitSelection_WaitUntilIdle(a);
    func_020477d4();
    UnitSelection_WaitUntilIdle(a);
}
