#include "types.h"
extern u32 Unit_GetProperty(u32 unit, u32 propertyId);
extern u32 UnitData_GetProperty(u32 templateIndex, u32 unitTypeIndex, u32 propertyId);
extern s32 Unit_ResolveAbilityProgressIndex(u32 o, u32 a, u32 b, s32 id, s32 s0, s32 s1, s32 s2, s32 s3, s32 s4);
extern const char gUnitFallbackAbilityProgressByte[];
static inline BOOL z(u32 unit) {
    return Unit_GetProperty(unit, 6) == 0;
}
s32 Unit_GetAbilityProgressPointer(u32 unit, s32 abilityId, s32 p2, s32 unitType, s32 e0, s32 e1, s32 e2) {
    u32 x;
    u32 y;
    s32 indexResult;
    if (unit == 0 || z(unit)) {
        x = UnitData_GetProperty(0, unitType, 0x5a) & 0xff;
        y = 0xff;
    } else {
        x = Unit_GetProperty(unit, 5) & 0xff;
        y = Unit_GetProperty(unit, 4) & 0xff;
    }
    indexResult = Unit_ResolveAbilityProgressIndex(unit, x, y, abilityId, p2, unitType, e0, e1, e2);
    if (unit == 0 || z(unit)) return 0;
    if (indexResult < 0 || indexResult >= 0xc8) {
        if (indexResult == -2) return (s32)gUnitFallbackAbilityProgressByte;
        return 0;
    }
    { s32 progressBase = Unit_GetProperty(unit, 0x26); progressBase += 4; return progressBase + indexResult; }
}

// linker-alias: gUnitFallbackAbilityProgressBytePadding gUnitFallbackAbilityProgressByte 1 .rodata
const char gUnitFallbackAbilityProgressByte[4] = { -128, 0, 0, 0 };
