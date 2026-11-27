#include "types.h"
extern u32 Battle_FindAiAbilityUnitRecord(u32 *s, u32 a, u32 b);
extern s32 Ability_PassesAiFilterModeOne(u32 a);
extern s32 Ability_PassesAiFilterModeFour(u32 a);
extern s32 Battle_CalculateAndTestAbilityTargetOutcome(u32 a, u32 b, u32 c);
typedef struct { u8 pad[0x18]; u32 f18; } O;
s32 Battle_IsAiAbilityTargetRecordAllowed(u32 *s, u32 a, u32 b, O *o)
{
    if (o == 0) o = (O *)Battle_FindAiAbilityUnitRecord(s, a, b);
    if (o != 0) {
        u32 f = o->f18;
        u32 m = f & 7;
        if (m == 1 || (f & 0x40) || (f & 0x400)) return 0;
        if (m == 0) {
            if (f & 8) return 0;
            if (Ability_PassesAiFilterModeOne(a) != 0 || Ability_PassesAiFilterModeFour(a) != 0) return 0;
        }
        return 1;
    }
    return Battle_CalculateAndTestAbilityTargetOutcome(*s, b, a);
}
