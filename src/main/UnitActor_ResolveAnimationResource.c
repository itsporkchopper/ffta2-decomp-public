#include "types.h"
extern u8 *UnitActor_GetUnit(u8 *o);
extern void Unit_ResolveAnimationResource(u8 *o, s32 a, s32 b, u32 c);
void UnitActor_ResolveAnimationResource(u8 *o, s32 a, s32 b)
{
    u32 f = (*(volatile u16 *)(o + 0xda) & 0x100) != 0;
    u8 *r = UnitActor_GetUnit(o);
    Unit_ResolveAnimationResource(r, a, b, f);
}
