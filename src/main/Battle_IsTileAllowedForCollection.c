#include "types.h"
extern s32 Map_GetTileInfo(void *tileInfoOut, s32 tileX, s32 tileY);
extern BOOL Battle_IsTileInfoAllowedForCollection(void *tileInfo);
BOOL Battle_IsTileAllowedForCollection(s32 tileX, s32 tileY) {
    u8 tileInfo[12];
    if (Map_GetTileInfo(tileInfo, tileX, tileY) == 0) return 0;
    if (Battle_IsTileInfoAllowedForCollection(tileInfo) != 0) return 1;
    return 0;
}
