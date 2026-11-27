#include "types.h"
typedef struct { u8 p0[0xf4]; void *fF4; } G;
typedef struct { u32 f0; u32 f4; } E;
extern G *gMapControl;
extern s32 Map_IsTileDataReady();
extern E *Map_GetCell();
u32 Map_GetMaskedTileFlags(s32 a, s32 b)
{
    E *e;
    if (Map_IsTileDataReady() == 0) return 0;
    e = Map_GetCell(gMapControl->fF4, a, b);
    if (e == 0) return 0;
    return e->f4 & 0x200f325f;
}
