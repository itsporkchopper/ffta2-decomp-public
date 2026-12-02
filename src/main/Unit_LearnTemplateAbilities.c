#include "types.h"

typedef struct {
    u8 pad[0xe];
    u16 h0e, h10, h12, h14, h16, h18;
    u8 b1a;
    u8 pad1b;
    u16 h1c, h1e, h20, h22, kind1AbilityId, kind2AbilityId;
} Q;

extern s32 Unit_GetProperty(s32 unit, s32 k);
extern void Unit_LearnAbility(s32 unit, s32 k, s32 abilityId, s32 kind);
extern s32 Unit_HasFixedLoadoutAbilityGroup(s32 p);
extern void Unit_LearnPrimaryAbilities(s32 unit, s32 k);

static inline BOOL chk(s32 unit)
{
    return (Unit_GetProperty(unit, 8) & 0x40) != 0;
}

void Unit_LearnTemplateAbilities(s32 unit, Q *eventTemplate)
{
    u32 r;

    if (chk(unit) != 0) {
        return;
    }
    if ((Unit_GetProperty(unit, 0xa) & 0xff) != 0) {
        Unit_LearnAbility(unit, 0xa, eventTemplate->h0e, 0);
        Unit_LearnAbility(unit, 0xa, eventTemplate->h10, 0);
        Unit_LearnAbility(unit, 0xa, eventTemplate->h12, 0);
        Unit_LearnAbility(unit, 0xa, eventTemplate->h14, 0);
        Unit_LearnAbility(unit, 0xa, eventTemplate->h16, 0);
        Unit_LearnAbility(unit, 0xa, eventTemplate->h18, 0);
    }
    r = Unit_GetProperty(unit, 0xb) & 0xff;
    if (Unit_HasFixedLoadoutAbilityGroup(unit) != 0) {
        if (eventTemplate->b1a == 0x56) goto skip;
    }
    if (r == 0) goto skip;
    Unit_LearnAbility(unit, 0xb, eventTemplate->h1c, 0);
    Unit_LearnAbility(unit, 0xb, eventTemplate->h1e, 0);
    Unit_LearnAbility(unit, 0xb, eventTemplate->h20, 0);
    Unit_LearnAbility(unit, 0xb, eventTemplate->h22, 0);
skip:
    Unit_HasFixedLoadoutAbilityGroup(unit);
    Unit_LearnAbility(unit, 0, eventTemplate->kind1AbilityId, 1);
    Unit_LearnAbility(unit, 0, eventTemplate->kind2AbilityId, 2);
    Unit_LearnPrimaryAbilities(unit, 0);
}
