#include "save_data.h"

extern u32 Unit_FindAtTile(u32 tileX, u32 tileY);
extern BOOL Unit_UsesThreeByTwoFootprint(u32 unit);
extern s32 SaveData_GetByteVariable(s32);
s32 BattleMapObject_IsTileAuxPlaybackAllowed(SaveMapObjectTileData *tileData)
{
    u32 unit = Unit_FindAtTile((u8)tileData->tileX, (u8)tileData->tileY);
    if (unit != 0 && Unit_UsesThreeByTwoFootprint(unit) != 0) return 0;

    if (tileData->auxPlaybackOverride == 0) {
        if (SaveData_GetByteVariable(0x171) != 0x2f) goto no;
    }
    return 1;
no:
    return 0;
}
