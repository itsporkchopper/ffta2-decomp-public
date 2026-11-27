#include "types.h"

typedef struct { u8 b0, b1, b2, b3, b4, b5, b6, b7, b8; } A;
typedef struct {
    u8 b0, b1, b2, b3;
    u8 pad[0xa];
    u16 h;
    u8 pad2[0xc];
    u8 b1c, b1d, b1e, b1f, b20;
    u8 pad3[3];
} S;
extern void MI_CpuFill8(void *, s32, s32);
extern u8 UnitRoster_CalculateBiasedGrowthAverage(u16);
extern void *Unit_FindOrCreateAndPlaceFromConfig(S *);
extern u8 *Battle_GetContext(void);
extern void UnitActor_GetOrCreateDefault(u8 *, void *);
extern void Unit_ConfigureReplacementTarget(void *, s32, s32, s32);

s32 EventScript_PlaceUnitFromCompactCommand(A *a, s32 flag)
{
    S s;
    u16 w = a->b6 | (a->b7 << 8);
    void *p;
    MI_CpuFill8(&s, 0, 0x24);
    s.b1 = a->b3;
    s.b1c = a->b2 & 0xf;
    s.b1d = (a->b2 >> 4) & 0xf;
    s.h |= 0x20;
    s.h |= 0x1000;
    s.b1e = 0;
    s.b1f = 4;
    s.b20 = 0;
    s.b3 = UnitRoster_CalculateBiasedGrowthAverage(s.h);
    if (flag != 0) {
        s.b20 = a->b8;
    }
    p = Unit_FindOrCreateAndPlaceFromConfig(&s);
    if (p == 0) {
        return 0;
    }
    UnitActor_GetOrCreateDefault(Battle_GetContext() + 0x1b8 + 0x9c00, p);
    Unit_ConfigureReplacementTarget(p, a->b4, a->b5, w);
    return 1;
}
