#include "types.h"
typedef struct { s32 x, y, z; } V3;
extern V3 gGraphicsMapRelativeViewEyeTemplate;
extern V3 gGraphicsMapRelativeViewUpTemplate;
extern s16 gFxSinCosFirstQuadrantView[];
extern BOOL Map_IsInitialized(void);
extern void Map_GetViewPosition(s16 *a, s16 *b);
extern void G3i_LookAt_(V3 *a, V3 *b, V3 *c, u32 d, u32 e);
void Graphics_SetMapRelativeViewMatrix(s32 a, s32 b, s32 ang, u32 e)
{
    V3 p = gGraphicsMapRelativeViewEyeTemplate;
    V3 z = {0, 0, 0};
    V3 q = gGraphicsMapRelativeViewUpTemplate;
    s16 sx, sy;
    if (Map_IsInitialized()) {
        s32 x, y;
        Map_GetViewPosition(&sx, &sy);
        x = sx + 0x80 - a;
        y = sy + 0x60 - b;
        p.x = x;
        p.y = y;
        z.x = x;
        z.y = y;
    }
    q.x = gFxSinCosFirstQuadrantView[(((u16)ang) >> 4) * 2];
    q.y = -gFxSinCosFirstQuadrantView[(((u16)ang) >> 4) * 2 + 1];
    G3i_LookAt_(&p, &q, &z, 1, e);
}
