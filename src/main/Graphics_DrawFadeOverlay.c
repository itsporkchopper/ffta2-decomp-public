#include "types.h"

typedef struct {
    s32 a;
    u8 b;
    s32 c;
} P;

typedef struct {
    s32 f0;
    u8 pad[0x2d0 - 4];
    u32 b0 : 1;
} G;

extern G gGraphicsCurrentScreenFadeValues;
extern void MTX_Identity44_(void *m);
extern s32 Graphics_AdvancePolygonId(void);
extern s32 Graphics_GetProjectionMatrixStorage(void);
extern void Graphics_QueueSolidFourVertexPrimitive(P *p, void *m, s16 *v, s32 c, s32 a, s32 b, s32 d, s32 e, s32 f);

void Graphics_DrawFadeOverlay(s32 arg)
{
    P p;
    s32 m[16];
    s16 v[12];
    s32 c;
    u32 vol;
    s32 t;

    if (gGraphicsCurrentScreenFadeValues.b0 != 1) {
        return;
    }
    t = (gGraphicsCurrentScreenFadeValues.f0 << 1) >> 12;
    if (t < 0) {
        t = -t;
    }
    vol = t + 1;
    p.a = 0;
    p.b = vol;
    if ((vol & 0xff) > 0x1f) {
        p.b = 0x1f;
    }
    p.c = 0;
    MTX_Identity44_(m);
    c = 0;
    v[0] = 0;
    v[1] = 0;
    v[2] = -0x4650;
    v[3] = 0;
    v[4] = 0xc0;
    v[5] = -0x4650;
    v[6] = 0x100;
    v[7] = 0xc0;
    v[8] = -0x4650;
    v[9] = 0x100;
    v[10] = 0;
    v[11] = -0x4650;
    if (gGraphicsCurrentScreenFadeValues.f0 >= 0) {
        c = 0x7fff;
    }
    Graphics_QueueSolidFourVertexPrimitive(&p, m, v, c, Graphics_AdvancePolygonId(), 0, Graphics_GetProjectionMatrixStorage(), arg, 1);
}
