#include "types.h"

typedef struct P {
    u8 p0[0x74];
    void *f74;
} P;

extern s32 MapCursor_GetMode(void);
extern void MapCursor_SetMode(s32 a);
extern s32 Unit_GetProperty(s32 a, s32 b);
extern void Battle_SetUnitWindowSelectionFromUnit(s32 a, s32 b);
extern u8 *UnitActor_FindByUnit(s32 a, s32 b);
extern s32 Unit_GetBattleSlotProperty(s32 a, s32 b);
extern void Map_WorldToTilePositionVector(u8 *out, u8 *in);
extern void MapCursor_SetTilePosition(s32 a, s32 b);

void Battle_PositionCursorAtUnit(s32 a, s32 id, s32 c)
{
    u8 buf[4];
    s32 y, x, s;
    u8 *p;

    x = c;
    s = MapCursor_GetMode();
    MapCursor_SetMode(0);
    Unit_GetProperty(id, 1);
    Battle_SetUnitWindowSelectionFromUnit(id, x);
    p = UnitActor_FindByUnit(a, id);
    if (p == 0) {
        x = (u8)Unit_GetBattleSlotProperty(id, 0x2e);
        y = (u8)Unit_GetBattleSlotProperty(id, 0x2f);
    } else {
        Map_WorldToTilePositionVector(buf, p + 0x30);
        x = buf[0];
        y = buf[2];
    }
    MapCursor_SetTilePosition(x, y);
    MapCursor_SetMode(s);
}
