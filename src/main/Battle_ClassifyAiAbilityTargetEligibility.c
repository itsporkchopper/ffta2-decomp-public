#include "types.h"
extern u32 Battle_FindAiAbilityUnitRecord(u32 *s, u32 a, u32 b);
extern u32 AbilityData_GetRecord(u32 a);
extern s32 Battle_IsAiAbilityTargetRecordAllowed(u32 *s, u32 a, u32 b, u32 o);
extern s32 Unit_HaveDifferentUnitFlagsBit0(u32 a, u32 b);
typedef struct { u32 pad[8]; u32 f20; } O;
typedef struct { u32 pad[8]; u32 b0 : 1; u32 b1 : 1; } P;
s32 Battle_ClassifyAiAbilityTargetEligibility(u32 *s, u32 a, u32 b)
{
    O *t;
    P *r;
    s32 fl;
    t = (O *)Battle_FindAiAbilityUnitRecord(s, b, a);
    if (t == 0) return 0;
    if (t->f20 & 0x200) return -2;
    if (t->f20 & 8) return 0;
    r = (P *)AbilityData_GetRecord(b);
    fl = Battle_IsAiAbilityTargetRecordAllowed(s, b, a, (u32)t) == 0 ? 1 : 0;
    if (r->b1 == 0 && *s == a) return 0;
    if (fl != 0) {
        if (t != 0) {
            if ((t->f20 & 1) == 0) return -1;
        } else {
            if (Unit_HaveDifferentUnitFlagsBit0(a, *s) == 0) return -1;
        }
    } else {
        if (t != 0) {
            if (t->f20 & 1) return -1;
        } else {
            if (Unit_HaveDifferentUnitFlagsBit0(a, *s) != 0) return -1;
        }
    }
    return 1;
}
