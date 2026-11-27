#include "types.h"
typedef struct { u8 f0, f1; u8 pad[2]; u32 f4; u8 f8[4]; } O;
extern s32 Map_IsTileDataReady();
extern void MI_CpuFill8();
extern BOOL Map_IsTileCellValid();
extern u8 Map_GetTileHeight();
extern u32 Map_GetMaskedTileFlags();
extern BOOL Map_GetTileSlopeCodes();
BOOL Map_GetTileInfo(O *o, s32 a, s32 b)
{
    MI_CpuFill8(o, 0, 0xc);
    if (Map_IsTileDataReady() == 0) return 0;
    if (Map_IsTileCellValid(a, b) == 0) {
        MI_CpuFill8(o, 0, 0xc);
        return 0;
    }
    o->f0 = 1;
    o->f1 = Map_GetTileHeight(a, b);
    o->f4 = Map_GetMaskedTileFlags(a, b);
    if (o->f4 & 0x40) {
        Map_GetTileSlopeCodes(o->f8, a, b);
    }
    return 1;
}
