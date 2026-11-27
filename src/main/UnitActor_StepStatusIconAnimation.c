#include "types.h"
typedef struct {
    u32 w[3];
    u32 f0c;
    u32 f10;
    u8 b14;
    u8 b15;
    u8 b16;
    u8 b17;
    u8 b18;
} S;
extern const s16 gFxSinCosFirstQuadrantView[];
extern void UnitActor_SelectNextStatusIcon(u8 *p, u32 *bits);
BOOL UnitActor_StepStatusIconAnimation(S *s)
{
    u32 n;
    BOOL r;
    if (s->b14 == 0) {
        return 0;
    }
    n = ++s->f0c;
    if (n > s->b17 + s->b18) {
        s->f0c = 0;
        s->f10 = 0;
        UnitActor_SelectNextStatusIcon(&s->b15, s->w);
        r = 0;
    } else if (n >= s->b17) {
        s->f10 = 0;
        r = 0;
    } else {
        if (n < 8) {
            s->f10 = (n << 12) >> 3;
        } else if (n <= s->b17 - 8) {
            s->f10 = 0x1000;
        } else {
            s->f10 = ((s->b17 - n) << 12) >> 3;
        }
        r = 1;
    }
    s->b16 = gFxSinCosFirstQuadrantView[((u16)(s->f0c * 2000 + (u32)&s->f0c) >> 4) * 2] >> 11;
    return r;
}
