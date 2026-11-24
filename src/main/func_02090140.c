#include "types.h"
typedef struct { u8 p0[0x10]; u8 f10, f11; } G;
extern G *gMapControl;
extern s32 Map_IsTileDataReady();
BOOL func_02090140(u8 *a, u8 *b)
{
    if (Map_IsTileDataReady() == 0) return 0;
    *a = gMapControl->f10;
    *b = gMapControl->f11;
    return 1;
}
