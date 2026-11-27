#include "types.h"
extern void BattleEffect_ApplyActorColorAndAlpha(u32, u32, u32, u32);
extern void UnitActor_SetRotation(u32, u32);
extern void UnitActor_SetScale(u32, u32, u32);
void BattleEffect_ApplyActorColorRotationAndScale(u32 a, u8 *b, u32 c, u32 d)
{
    BattleEffect_ApplyActorColorAndAlpha(a, c, d, b[0x21b]);
    UnitActor_SetRotation(c, (u16)*(u32 *)(b + 0x200));
    UnitActor_SetScale(c, *(u32 *)(b + 0x208), *(u32 *)(b + 0x20c));
}
