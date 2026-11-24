#include "types.h"

typedef struct {
    u8 p0[0x1a];
    u8 growthStage;
    u8 p1b;
    u8 b1c;
    u8 p1d[0x17];
    u16 h34, h36, h38, h3a, h3c, h3e, h40, h42;
} UnitGrowthView;

extern s32 Unit_GetProperty(UnitGrowthView *o, s32 n);
extern s32 Unit_CalculateGrowthProperty(UnitGrowthView *o, s32 a, s32 b, s32 c, s32 mn, s32 mx);

static inline BOOL z6(UnitGrowthView *unit) { return Unit_GetProperty(unit, 6) == 0; }
static inline BOOL t1(UnitGrowthView *unit) { return (Unit_GetProperty(unit, 8) & 1) != 0; }
static inline BOOL t4(UnitGrowthView *unit) { return (Unit_GetProperty(unit, 8) & 4) != 0; }
static inline BOOL t20(UnitGrowthView *unit) { return (Unit_GetProperty(unit, 8) & 0x20) != 0; }

s32 Unit_AdvanceGrowthStage(UnitGrowthView *unit)
{
    s32 nextGrowthStage;
    s32 s5, s6;

    if (z6(unit)) {
        return 0;
    }
    nextGrowthStage = Unit_GetProperty(unit, 0xe) + 1;
    if (nextGrowthStage > 99) {
        unit->growthStage = 99;
        return 0;
    }
    s5 = 0;
    s6 = 0;
    unit->growthStage = nextGrowthStage;
    if (!t1(unit)) {
        if (!t4(unit)) {
            s6 = 1;
        }
    }
    if (s6 != 0) {
        if (!t20(unit)) {
            s5 = 1;
        }
    }
    unit->h36 = Unit_CalculateGrowthProperty(unit, 0x1e, 0x5f, 0x60, 0, s5 != 0 ? 999 : 9999);
    unit->h3a = Unit_CalculateGrowthProperty(unit, 0x20, 0x61, 0x62, 0, 999);
    unit->h34 = unit->h36;
    unit->h38 = 0;
    unit->h3c = Unit_CalculateGrowthProperty(unit, 0x21, 0x65, 0x66, 1, 999);
    unit->h3e = Unit_CalculateGrowthProperty(unit, 0x22, 0x67, 0x68, 1, 999);
    unit->h40 = Unit_CalculateGrowthProperty(unit, 0x23, 0x69, 0x6a, 1, 999);
    unit->h42 = Unit_CalculateGrowthProperty(unit, 0x24, 0x6b, 0x6c, 1, 999);
    unit->b1c = Unit_CalculateGrowthProperty(unit, 0x11, 0x63, 0x64, 0x32, 0x95);
    return 1;
}
