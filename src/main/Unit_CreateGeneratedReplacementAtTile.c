#include "types.h"

typedef struct {
    u8 f0, f1, f2, f3;
    u8 pad4[10];
    u16 fe;
    u8 pad10[12];
    u8 f1c, f1d, f1e, f1f, f20;
    u8 pad21[3];
} S;

typedef struct {
    u8 pad[4];
    u16 f4;
    u16 f6;
    u8 f8;
    u8 pad9[15];
    u16 f18;
} R;

extern void MI_CpuFill8(void *, s32, s32);
extern s32 Unit_GetProperty(void *, s32);
extern u8 Unit_AdjustGeneratedGrowthStage(u8, u16);
extern void *Battle_FindUnitAtTile(u8, u8);
extern void *Unit_FindOrCreateAndPlaceFromConfig(S *);
extern void Unit_AssignNumber(void *);
extern void Unit_LearnPrimaryAbilities(void *, s32);

static inline BOOL bit(void *p, u32 m)
{
    return (Unit_GetProperty(p, 8) & m) != 0;
}

void *Unit_CreateGeneratedReplacementAtTile(void *a, u8 b, u8 c, u8 d)
{
    S s;
    void *q;
    R *r;
    s32 fl;
    MI_CpuFill8(&s, 0, 0x24);
    s.f1c = b;
    s.f1d = c;
    s.f1 = 0x80;
    s.f1e = d;
    s.fe = 1;
    s.f1f = 1;
    s.f20 = 0;
    s.f3 = Unit_GetProperty(a, 0xe);
    s.f3 = Unit_AdjustGeneratedGrowthStage(s.f3, s.fe);
    a = Battle_FindUnitAtTile(b, c);
    fl = 0;
    if (bit(a, 0x20)) {
        if (bit(a, 0x1000)) fl = 1;
    }
    if (fl != 0) {
        Unit_GetProperty(a, 1);
        s.f20 = ((R *)a)->f8;
        ((R *)a)->f8 = 0;
    }
    q = Unit_FindOrCreateAndPlaceFromConfig(&s);
    Unit_AssignNumber(q);
    Unit_LearnPrimaryAbilities(q, 0);
    r = (R *)Unit_GetProperty(q, 1);
    r->f4 = Unit_GetProperty(q, 0x1d);
    r->f6 = 0;
    r->f18 = 0xff;
    return q;
}
