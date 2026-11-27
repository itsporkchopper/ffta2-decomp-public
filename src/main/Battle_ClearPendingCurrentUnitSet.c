#include "types.h"
extern u8 *Battle_GetContext(void);
void Battle_ClearPendingCurrentUnitSet(void)
{
    *(u32 *)(Battle_GetContext() + 0xc930) &= ~0x20;
}
