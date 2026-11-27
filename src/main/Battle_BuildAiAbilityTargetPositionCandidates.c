#include "types.h"

typedef struct { u8 pad[0x18]; u32 f18; u32 f1c; u32 f20; } R;
typedef struct { u8 pad[0xb]; u8 b; u8 pad2[0x14]; u32 b0 : 1; u32 b1 : 1; } T;

extern R *Battle_FindAiAbilityUnitRecord(u32 *a, u32 b, u32 c);
extern T *AbilityData_GetRecord(u32 b);
extern s32 Battle_BuildAiAbilityCandidateAtCurrentTile(u32 *a, u32 b, u32 c);
extern s32 Battle_BuildAiPlacementPositionCandidates(u32 *a, u32 b, u32 c);
extern s32 Ability_UsesSelfCenteredTargeting(u32 b);
extern s32 Ability_UsesDiamondTargetingExceptAdjacentCase(u32 b);
extern s32 Battle_BuildAiSelfTargetPositionCandidates(u32 *a, u32 b, s32 c);
extern s32 Battle_BuildAiAbilityPositionCandidates(u32 *a, u32 b, u32 c, u32 d);
extern s32 Battle_BuildAiAbilityCandidatesForUnitTarget(u32 *a, u32 b, u32 c, u32 d);

s32 Battle_BuildAiAbilityTargetPositionCandidates(u32 *a, u32 b, u32 c, u32 d)
{
    R *r;
    T *t;
    u32 v;
    r = Battle_FindAiAbilityUnitRecord(a, b, c);
    t = AbilityData_GetRecord(b);
    if (!t->b1) {
        if (*a == c) {
            return 0;
        }
    } else if (*a == c && r != 0) {
        if (r->f20 & 8) {
            return 0;
        }
        v = r->f18;
        if ((v & 7) == 1 || (v & 0x40)) {
            return 0;
        }
    }
    if (r != 0 && (r->f20 & 0x100)) {
        return 0;
    }
    if (t->b == 0xb) {
        return Battle_BuildAiAbilityCandidateAtCurrentTile(a, b, c);
    }
    if (t->b == 5) {
        return Battle_BuildAiPlacementPositionCandidates(a, b, c);
    }
    if (Ability_UsesSelfCenteredTargeting(b) != 0) {
        if (*a == c) {
            return Battle_BuildAiSelfTargetPositionCandidates(a, b, -1);
        }
        return Battle_BuildAiAbilityPositionCandidates(a, b, c, d);
    }
    if (Ability_UsesDiamondTargetingExceptAdjacentCase(b) == 0) {
        return Battle_BuildAiAbilityCandidatesForUnitTarget(a, b, c, d);
    }
    if (*a == c) {
        return Battle_BuildAiSelfTargetPositionCandidates(a, b, -1);
    }
    return Battle_BuildAiAbilityPositionCandidates(a, b, c, d);
}
