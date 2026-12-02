#include "types.h"
typedef struct { u8 p0[0xf4]; void *tileDataSection; } G;
typedef struct { u32 f0; u32 tileFlags; } E;
extern G *gMapControl;
extern s32 Map_IsTileDataReady();
extern E *Map_GetCell();
void Map_ClearSavedTileHighBit(s32 tileX, s32 tileY)
{
    E *mapCell;
    if (Map_IsTileDataReady() == 0) return;
    mapCell = Map_GetCell(gMapControl->tileDataSection, tileX, tileY);
    if (mapCell != 0) mapCell->tileFlags &= ~0x20000000;
}
