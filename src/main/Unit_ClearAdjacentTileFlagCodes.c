#include "unit.h"

extern u32 Unit_GetProperty(void *, s32);
extern void Unit_GetTilePosition(void *, u8 *, u8 *);
extern void SaveData_ClearTileFlagCode(s32, s32);

static inline BOOL z6(void *unit) { return Unit_GetProperty(unit, 6) == 0; }
static inline BOOL t20(void *unit) { return (Unit_GetProperty(unit, 8) & 0x20) != 0; }
static inline BOOL t1000(void *unit) { return (Unit_GetProperty(unit, 8) & 0x1000) != 0; }

void Unit_ClearAdjacentTileFlagCodes(Unit *unit)
{
    u8 tilePosition[2];
    s32 unitFlagsBits5And12Set;
    if (z6(unit)) return;
    unitFlagsBits5And12Set = 0;
    if (t20(unit)) {
        if (t1000(unit)) unitFlagsBits5And12Set = 1;
    }
    if (unitFlagsBits5And12Set == 0) return;
    Unit_GetProperty(unit, 1);
    Unit_GetTilePosition(unit, &tilePosition[1], &tilePosition[0]);
    unit->assignedSelector = 0;
    SaveData_ClearTileFlagCode((u8)(tilePosition[1] - 1), tilePosition[0]);
    SaveData_ClearTileFlagCode((u8)(tilePosition[1] + 1), tilePosition[0]);
    SaveData_ClearTileFlagCode(tilePosition[1], (u8)(tilePosition[0] - 1));
    SaveData_ClearTileFlagCode(tilePosition[1], (u8)(tilePosition[0] + 1));
}
