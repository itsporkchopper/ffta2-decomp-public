#include "types.h"

typedef struct {
    u8 pad[0xe];
    u16 h0e, h10, h12, h14, h16, h18;
    u8 b1a;
    u8 pad1b;
    u16 h1c, h1e, h20, h22, h24, h26;
} Q;

extern s32 Unit_GetProperty(s32 p, s32 k);
extern void Unit_LearnAbility(s32 p, s32 k, s32 v, s32 f);
extern s32 Unit_HasFixedLoadoutAbilityGroup(s32 p);
extern void Unit_LearnPrimaryAbilities(s32 p, s32 k);

static inline BOOL chk(s32 p)
{
    return (Unit_GetProperty(p, 8) & 0x40) != 0;
}

void Unit_LearnTemplateAbilities(s32 p, Q *q)
{
    u32 r;

    if (chk(p) != 0) {
        return;
    }
    if ((Unit_GetProperty(p, 0xa) & 0xff) != 0) {
        Unit_LearnAbility(p, 0xa, q->h0e, 0);
        Unit_LearnAbility(p, 0xa, q->h10, 0);
        Unit_LearnAbility(p, 0xa, q->h12, 0);
        Unit_LearnAbility(p, 0xa, q->h14, 0);
        Unit_LearnAbility(p, 0xa, q->h16, 0);
        Unit_LearnAbility(p, 0xa, q->h18, 0);
    }
    r = Unit_GetProperty(p, 0xb) & 0xff;
    if (Unit_HasFixedLoadoutAbilityGroup(p) != 0) {
        if (q->b1a == 0x56) goto skip;
    }
    if (r == 0) goto skip;
    Unit_LearnAbility(p, 0xb, q->h1c, 0);
    Unit_LearnAbility(p, 0xb, q->h1e, 0);
    Unit_LearnAbility(p, 0xb, q->h20, 0);
    Unit_LearnAbility(p, 0xb, q->h22, 0);
skip:
    Unit_HasFixedLoadoutAbilityGroup(p);
    Unit_LearnAbility(p, 0, q->h24, 1);
    Unit_LearnAbility(p, 0, q->h26, 2);
    Unit_LearnPrimaryAbilities(p, 0);
}
