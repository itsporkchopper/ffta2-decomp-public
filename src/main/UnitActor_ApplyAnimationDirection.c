#include "types.h"
extern u32 UnitActor_GetUnit(void);
extern BOOL func_0206558c(u32);
extern void Unit_GetBattleSlotProperty(u32, u32);
extern void SpriteAnim_SetDirection(u8 *, u32);
typedef struct { u8 pad[0x10]; u8 *p; } O;
void UnitActor_ApplyAnimationDirection(u32 a, O *o, u32 c, u32 d)
{
    u32 h = UnitActor_GetUnit();
    if (func_0206558c(h)) Unit_GetBattleSlotProperty(h, 0x30);
    SpriteAnim_SetDirection(o->p, c);
    if (d) o->p[0x142] = c;
}
