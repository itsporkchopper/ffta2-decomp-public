#include "types.h"
extern u8 *Battle_GetContext(void);
extern u32 Rand_NextU32(s32 a);
extern void *UnitActor_FindByUnit(void *p, s32 a);
extern u16 UnitActor_NextRandomU16(void *p);
u16 UnitActor_NextRandomU16ByUnit(s32 a)
{
    void *h;
    if (a == 0 || Battle_GetContext() == 0) return Rand_NextU32(0);
    h = UnitActor_FindByUnit(Battle_GetContext() + 0x9db8, a);
    if (h == 0) return Rand_NextU32(0);
    return UnitActor_NextRandomU16(h);
}
