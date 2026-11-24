#include "types.h"
extern BOOL func_02047768(void);
void UnitSelection_WaitUntilIdle(void *self)
{
    do {
        (*(void (**)(s32))((u8 *)self + 0xc))(1);
    } while (func_02047768() == 0);
}
