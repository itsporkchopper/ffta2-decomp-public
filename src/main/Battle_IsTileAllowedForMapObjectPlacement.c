#include "types.h"
extern s32 Map_GetTileInfo(void *tileInfoOut, s32 tileX, s32 tileY);
extern BOOL Battle_IsTileInfoAllowedForMapObjectPlacement(void *tileInfo);
BOOL Battle_IsTileAllowedForMapObjectPlacement(s32 tileX, s32 tileY) {
    u8 tileInfo[12];
    if (Map_GetTileInfo(tileInfo, tileX, tileY) == 0) return 0;
    return Battle_IsTileInfoAllowedForMapObjectPlacement(tileInfo);
}
