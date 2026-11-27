#include "types.h"
extern BOOL UnitSelection_IsIdle(void);
void UnitSelection_WaitUntilIdle(void *self)
{
    do {
        (*(void (**)(s32))((u8 *)self + 0xc))(1);
    } while (UnitSelection_IsIdle() == 0);
}
