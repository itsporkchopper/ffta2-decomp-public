#include "types.h"
extern s32 Map_GetTileInfo(void *out, s32 a, s32 b);
extern BOOL Battle_IsTileInfoAllowedForCollection(void *p);
BOOL Battle_IsTileAllowedForCollection(s32 a, s32 b) {
    u8 buf[12];
    if (Map_GetTileInfo(buf, a, b) == 0) return 0;
    if (Battle_IsTileInfoAllowedForCollection(buf) != 0) return 1;
    return 0;
}
