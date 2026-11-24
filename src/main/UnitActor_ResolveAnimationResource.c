#include "types.h"
extern u8 *UnitActor_GetUnit(u8 *o);
extern void Unit_ResolveAnimationResource(u8 *o, s32 a, s32 b, u32 c);
void UnitActor_ResolveAnimationResource(u8 *actor, s32 animationId, s32 b)
{
    u32 f = (*(volatile u16 *)(actor + 0xda) & 0x100) != 0;
    u8 *unit = UnitActor_GetUnit(actor);
    Unit_ResolveAnimationResource(unit, animationId, b, f);
}
