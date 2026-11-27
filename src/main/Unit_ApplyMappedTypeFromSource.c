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
extern s32 Unit_GetDataProperty(void *, s32);
extern void Unit_LearnAbility(void *, s32, s32, s32);
extern void BattleSlot_UpdateDerivedProperties(void);

static inline BOOL zero6(void *t)
{
    return Unit_GetProperty(t, 6) == 0;
}

O *Unit_ApplyMappedTypeFromSource(O *o, void *b)
{
    s32 r5 = 0x9d;
    s32 r2;
    if (zero6(o) || zero6(b)) return 0;
    switch (Unit_GetProperty(b, 6)) {
    case 0x5c: r5 = 0x9d; break;
    case 0x5d: r5 = 0x9e; break;
    case 0x5e: r5 = 0x9f; break;
    case 0x5f: r5 = 0xa0; break;
    case 0x60: r5 = 0xa1; break;
    case 0x61: r5 = 0xa2; break;
    }
    o->f6 = r5;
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
    Unit_LearnAbility(o, 0xa, 0x180, 0);
    Unit_LearnAbility(o, 0xa, 0x184, 0);
    Unit_LearnAbility(o, 0xa, 0x187, 0);
    r2 = 0;
    switch (r5) {
    case 0x9e: r2 = 0x183; break;
    case 0x9f: r2 = 0x182; break;
    case 0xa0: r2 = 0x181; break;
    case 0xa1: r2 = 0x186; break;
    case 0xa2: r2 = 0x185; break;
    }
    if (r2 != 0) Unit_LearnAbility(o, 0xa, r2, 0);
    if (Unit_GetProperty(o, 1) != 0) BattleSlot_UpdateDerivedProperties();
    return o;
}
