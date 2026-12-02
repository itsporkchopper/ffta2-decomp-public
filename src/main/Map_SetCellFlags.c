#include "types.h"
typedef struct { u32 a, tileFlags, c; } C;
typedef struct { u8 pad[0xf4]; void *tileDataSection; } S;
extern S *gMapControl;
extern s32 Map_IsTileDataReady(void);
extern C *Map_GetCell(void *, u32, u32);
void Map_SetCellFlags(u32 tileX, u32 tileY, u32 flagMask, s32 setFlags)
{
    C *mapCell;
    if (Map_IsTileDataReady() == 0) return;
    mapCell = Map_GetCell(gMapControl->tileDataSection, tileX, tileY);
    if (mapCell == 0) return;
    if (setFlags != 0) {
        mapCell->tileFlags |= flagMask;
    } else {
        mapCell->tileFlags &= ~flagMask;
    }
}
