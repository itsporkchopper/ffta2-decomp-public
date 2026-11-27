#include "types.h"
extern u8 *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *, u32);

void UnitActor_UnlockAlphaFactorByUnit(u32 a)
{
    u8 *r = UnitActor_FindByUnit(Battle_GetContext() + 0x9db8, a);
    if (r != 0) {
        *(u16 *)(r + 0xda) &= ~0x40;
    }
}
