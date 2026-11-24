#include "types.h"
typedef struct { u8 p0[0xf4]; void *fF4; } G;
extern G *data_0212eea8;
extern s32 Map_IsTileDataReady();
extern u8 *Map_GetCell();
u8 func_02090250(s32 a, s32 b)
{
    u8 *e;
    if (Map_IsTileDataReady() == 0) return 0;
    e = Map_GetCell(data_0212eea8->fF4, a, b);
    if (e == 0) return 0;
    return *e;
}
