#include "types.h"

typedef struct U U;

extern u32 Unit_GetProperty(U *unit, u32 n);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern u16 Unit_CalculateDerivedProperty(U *unit, u16 *arr, s32 kind);

static inline BOOL z6(U *unit)
{
    return Unit_GetProperty(unit, 6) == 0;
}

static inline BOOL tm(U *unit, u32 flagMask)
{
    return (Unit_GetProperty(unit, 8) & flagMask) != 0;
}

void Unit_CalculateEquipmentStats(u16 *out, U *unit, u16 *equipmentOverride)
{
    u32 r7;

    if (out != 0) MI_CpuFill8(out, 0, 0x10);
    if (z6(unit)) return;
    if (tm(unit, 0x20)) return;
    r7 = 0;
    if (tm(unit, 0x20)) {
        if (tm(unit, 0x1000)) r7 = 1;
    }
    if (r7) return;
    out[0] = Unit_CalculateDerivedProperty(unit, equipmentOverride, 0x21);
    out[1] = Unit_CalculateDerivedProperty(unit, equipmentOverride, 0x22);
    out[2] = Unit_CalculateDerivedProperty(unit, equipmentOverride, 0x23);
    out[3] = Unit_CalculateDerivedProperty(unit, equipmentOverride, 0x24);
    out[4] = Unit_CalculateDerivedProperty(unit, equipmentOverride, 0x5d);
    out[5] = Unit_CalculateDerivedProperty(unit, equipmentOverride, 0x5e);
    out[6] = Unit_CalculateDerivedProperty(unit, equipmentOverride, 0x75);
    out[7] = Unit_CalculateDerivedProperty(unit, equipmentOverride, 0x11);
}
