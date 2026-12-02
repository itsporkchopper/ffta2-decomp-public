#include "types.h"
typedef struct { u8 valid; u8 p[3]; u32 tileFlags; } TileInfo;
BOOL Battle_IsTileInfoAllowedForCollection(TileInfo *tileInfo) {
    BOOL allowed;
    if (tileInfo->valid == 0) return 0;
    switch (tileInfo->tileFlags & 0x2000000d) { default: allowed = 0; break; case 0: allowed = 1; }
    return allowed;
}
