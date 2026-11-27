#include "types.h"
typedef struct { u8 f0; u8 f1; s8 f2; s8 f3; } S;
extern s32 abs();
BOOL Battle_IsTileSearchHeightStepAllowed(S *s, s32 x, s32 y)
{
    s8 d;
    s8 a;
    BOOL r;
    if (s->f1 == 5) return 1;
    d = (s8)(y / 16) - (s8)(x / 16);
    if (d < 0) {
        a = abs(s->f3);
        if (abs(d) > a) r = 0; else r = 1;
    } else {
        a = abs(s->f2);
        if (abs(d) > a) r = 0; else r = 1;
    }
    return r;
}
