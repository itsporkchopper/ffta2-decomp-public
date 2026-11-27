#include "types.h"
typedef struct { s32 key; s32 val; } Pt;
typedef struct {
    Pt *tab[2];
    u16 lim[2];
    u8 cnt[2];
    u16 lo : 4;
    u16 mode : 4;
    u16 rest : 8;
} Obj;
extern s32 Curve_EvaluateLinearTrack(Obj *, s32, s32);
extern s32 Curve_ApplyIntegerRandomVariation(Obj *, s32, s32);

s32 Curve_EvaluateLinearIntegerChannel(Obj *o, s32 x)
{
    s32 a;
    s32 b;
    if (o->cnt[0] == 0) {
        a = 0;
    } else if (o->cnt[0] == 1) {
        a = o->tab[0][0].val;
    } else {
        a = Curve_EvaluateLinearTrack(o, x, 0);
    }
    if (o->cnt[1] == 0) {
        return a;
    }
    if (o->cnt[1] == 1) {
        b = o->tab[1][0].val;
    } else {
        b = Curve_EvaluateLinearTrack(o, x, 1);
    }
    return Curve_ApplyIntegerRandomVariation(o, a, b);
}
