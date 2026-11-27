#include "types.h"

typedef struct { u8 p0[0x6a]; u8 f6a; u8 p1[0x39]; s32 fa4; } O;
extern s32 _s32_div_f(s32 a, s32 b);

BOOL UiSequence_StepOpacityFadeOut(O *o, s32 n)
{
    if (o == 0) {
        return 1;
    }
    if (o->fa4 >= n) {
        return 1;
    }
    o->fa4++;
    o->f6a = 0x80 - _s32_div_f(o->fa4 << 7, n);
    return o->fa4 >= n;
}
