#include "types.h"

typedef struct {
    u8 p0[6];
    u8 f6;
    u8 p7[7];
    u8 fe;
    u8 pf;
    u16 f10;
    u16 f12;
    u8 p14[9];
    u8 f1d, f1e, f1f, f20, f21, f22, f23, f24, f25;
} O;

extern s32 Unit_GetProperty(void *, s32);
extern s32 Unit_HasResettableType(void *);
extern void Unit_ClearPrimaryAbilityLearning(void *, s32);
extern s32 Unit_GetDataProperty(void *, s32);
extern void BattleSlot_UpdateDerivedProperties(void);

static inline BOOL zero6(void *t)
{
    return Unit_GetProperty(t, 6) == 0;
}

O *Unit_ResetTypeAndBaseProperties(O *o)
{
    if (zero6(o)) return 0;
    if (Unit_HasResettableType(o) == 0) return 0;
    Unit_ClearPrimaryAbilityLearning(o, 1);
    o->f6 = 0x34;
    o->f10 = Unit_GetDataProperty(o, 0x4d);
    o->f12 = Unit_GetDataProperty(o, 0x4e);
    o->fe = Unit_GetDataProperty(o, 0x7a);
    o->f1d = 1;
    o->f1e = Unit_GetDataProperty(o, 0x6d);
    o->f1f = Unit_GetDataProperty(o, 0x6e);
    o->f20 = Unit_GetDataProperty(o, 0x6f);
    o->f21 = Unit_GetDataProperty(o, 0x70);
    o->f22 = Unit_GetDataProperty(o, 0x71);
    o->f23 = Unit_GetDataProperty(o, 0x72);
    o->f24 = Unit_GetDataProperty(o, 0x73);
    o->f25 = Unit_GetDataProperty(o, 0x74);
    if (Unit_GetProperty(o, 1) != 0) BattleSlot_UpdateDerivedProperties();
    return o;
}
