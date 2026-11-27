#include "types.h"

typedef struct {
    u8 pad[0x38];
    s16 h38, h3a, h3c, h3e;
    u16 h40, h42, h44, h46, h48, h4a;
} Er;
typedef struct { u8 pad[0x28]; Er *p28; } S;

extern const s16 gFxSinCosFirstQuadrantView[];
extern s32 _s32_div_f(s32, s32);

void Scene3D_UpdateBackgroundScaleOscillation(S *s)
{
    Er *r = s->p28;
    u16 ang;
    s16 t, v;
    s32 a, b;

    ang = _s32_div_f(r->h42 * 0xffff, r->h40);
    t = gFxSinCosFirstQuadrantView[(ang >> 4) * 2];
    b = r->h3a;
    a = r->h38;
    t = (t + 0x1000);
    a = a - b;
    v = t / 2;
    r->h48 = b + (a * v) / 4096;

    ang = _s32_div_f(r->h46 * 0xffff, r->h44);
    t = gFxSinCosFirstQuadrantView[(ang >> 4) * 2];
    b = r->h3e;
    a = r->h3c;
    t = (t + 0x1000);
    a = a - b;
    v = t / 2;
    r->h4a = b + (a * v) / 4096;

    r->h42 = r->h42 + 1;
    if (r->h42 == r->h40) {
        r->h42 = 0;
    }
    r->h46 = r->h46 + 1;
    if (r->h46 == r->h44) {
        r->h46 = 0;
    }
}
