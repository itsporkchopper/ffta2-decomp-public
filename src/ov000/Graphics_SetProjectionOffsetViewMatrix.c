#include "types.h"
typedef struct { s32 x, y, z; } V3;
extern V3 data_ov000_01fffd6c;
extern V3 data_ov000_01fffd78;
extern s16 gFxSinCosFirstQuadrantView[8192];
extern void G3i_LookAt_(V3 *, V3 *, V3 *, s32, void *);
void Graphics_SetProjectionOffsetViewMatrix(s32 x, s32 y, u32 ang, void *buf)
{
    s32 i = ((s32)(u16)ang >> 4) * 2;
    V3 a = data_ov000_01fffd6c;
    V3 z = {0, 0, 0};
    V3 b;
    b = data_ov000_01fffd78;
    a.x -= x << 5;
    a.y -= y << 5;
    z.x -= x << 5;
    z.y -= y << 5;
    b.x = gFxSinCosFirstQuadrantView[i];
    b.y = -gFxSinCosFirstQuadrantView[i + 1];
    G3i_LookAt_(&a, &b, &z, 1, buf);
}
