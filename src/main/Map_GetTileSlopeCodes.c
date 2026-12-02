#include "types.h"
typedef struct { u8 p0[0xf4]; void *tileDataSection; } G;
typedef struct { u32 f0; u32 tileFlags; } E;
extern G *gMapControl;
extern s32 Map_IsTileDataReady();
extern E *Map_GetCell();
BOOL Map_GetTileSlopeCodes(u8 *slopeCodesOut, s32 tileX, s32 tileY)
{
    E *mapCell;
    if (Map_IsTileDataReady() == 0) return 0;
    mapCell = Map_GetCell(gMapControl->tileDataSection, tileX, tileY);
    if (mapCell == 0) return 0;
    slopeCodesOut[0] = 0;
    if ((mapCell->tileFlags & 0x40) == 0) return 0;
    slopeCodesOut[0] = 1;
    if (mapCell->tileFlags & 0x100) slopeCodesOut[0] = 2;
    slopeCodesOut[1] = 0;
    if (mapCell->tileFlags & 0x80) slopeCodesOut[1] = 3;
    return 1;
}
