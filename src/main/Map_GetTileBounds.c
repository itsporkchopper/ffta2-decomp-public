#include "types.h"
typedef struct { u8 p0[0x14]; u8 f[4]; } G;
extern G *gMapControl;
extern s32 Map_IsTileDataReady();
BOOL Map_GetTileBounds(u8 *out)
{
    if (Map_IsTileDataReady() == 0) return 0;
    out[0] = gMapControl->f[0];
    out[1] = gMapControl->f[1];
    out[2] = gMapControl->f[2];
    out[3] = gMapControl->f[3];
    return 1;
}
