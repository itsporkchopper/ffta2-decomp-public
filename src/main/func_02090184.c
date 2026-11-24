#include "types.h"
typedef struct { u8 p0[0x14]; u8 f[4]; } G;
extern G *data_0212eea8;
extern s32 Map_IsTileDataReady();
BOOL func_02090184(u8 *a)
{
    if (Map_IsTileDataReady() == 0) return 0;
    a[0] = data_0212eea8->f[0];
    a[1] = data_0212eea8->f[1];
    a[2] = data_0212eea8->f[2];
    a[3] = data_0212eea8->f[3];
    return 1;
}
