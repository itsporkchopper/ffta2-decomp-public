#include "types.h"
typedef struct { u8 p[0x5e]; s16 f5e, f60, f62, f64; } G;
extern G *gMapControl;
extern s32 Map_IsTileDataReady(void);
s32 Map_GetViewBounds(s16 *a)
{
    if (Map_IsTileDataReady() == 0) return 0;
    a[0] = gMapControl->f5e;
    a[2] = gMapControl->f62;
    a[1] = gMapControl->f60;
    a[3] = gMapControl->f64;
    return 1;
}
