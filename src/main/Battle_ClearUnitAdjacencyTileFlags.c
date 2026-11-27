#include "types.h"
extern void Map_GetTileDimensions(u8 *a, u8 *b);
extern void SaveData_UpdateTileFlagRectangle(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g);
extern void Unit_MarkAllBattleSlotAdjacentTileCodes(void);
void Battle_ClearUnitAdjacencyTileFlags(void)
{
    u8 a, b;
    Map_GetTileDimensions(&a, &b);
    SaveData_UpdateTileFlagRectangle(2, 0, 0, 0, 0, a, b);
    Unit_MarkAllBattleSlotAdjacentTileCodes();
}
