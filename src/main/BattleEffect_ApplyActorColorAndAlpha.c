#include "types.h"
typedef struct { u8 pad[0xfe]; u8 f:1; u8 skip:1; } O;
extern void UnitActor_SetColor(u32, u32);
extern void UnitActor_SetAlpha(u32, u32);
void BattleEffect_ApplyActorColorAndAlpha(O *o, u32 a, u32 b, u32 c)
{
    if (o->skip == 1) return;
    UnitActor_SetColor(a, b);
    UnitActor_SetAlpha(a, c);
}
