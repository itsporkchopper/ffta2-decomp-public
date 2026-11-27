#include "types.h"
extern s32 Unit_IgnoresAbilityReflection(u32 a);
extern s32 Ability_IsReflectable(u32 a);
extern s32 Unit_CanReflectAbilities(u32 a);
extern s32 Unit_HasRecordedAbilityReflection(u32 a);
typedef struct { u8 p0[0x10]; u32 f10; u32 f14; u32 f18; u32 p1c; u32 f20; u16 f24; } S;

void Battle_ExcludeAiReflectedAbilityTarget(u32 *a, S *s, s32 c)
{
    if (s->f20 & 8) return;
    if (Unit_IgnoresAbilityReflection(a[0]) != 0) return;
    if (Ability_IsReflectable(s->f24) == 0) return;
    if (c == 0 && Unit_CanReflectAbilities(s->f10) != 0) goto ok;
    if (Unit_HasRecordedAbilityReflection(s->f10) == 0) return;
ok:
    s->f20 |= 8;
    s->f18 = 0;
}
