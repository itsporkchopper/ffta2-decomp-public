#include "types.h"
extern s32 Map_GetTileInfo(void *out, s32 a, s32 b);
extern BOOL Battle_IsTileInfoAllowedForMapObjectPlacement(void *p);
BOOL Battle_IsTileAllowedForMapObjectPlacement(s32 a, s32 b) {
    u8 buf[12];
    if (Map_GetTileInfo(buf, a, b) == 0) return 0;
    return Battle_IsTileInfoAllowedForMapObjectPlacement(buf);
}
