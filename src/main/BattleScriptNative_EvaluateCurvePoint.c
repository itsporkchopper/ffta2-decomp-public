#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char data_0211dc90[];
extern s32 _ffix(u32);
typedef struct { u32 x, y, z, w; } E;
typedef struct { u8 pad[0xc]; s8 f0c, f0d, p[2]; E e[1]; } W;
typedef struct { u8 pad[0x2d0]; W *f2d0; } S;
typedef struct { u32 x, y, z, w; } R;
extern R Curve_EvaluatePointF32(E *, s32, s32);
s32 BattleScriptNative_EvaluateCurvePoint(S *s)
{
    s32 a;
    s32 *b, *c, *d;
    R r;
    W *w = s->f2d0;
    ScriptVm_ReadArguments(s, data_0211dc90, &a, &b, &c, &d);
    r = Curve_EvaluatePointF32(&w->e[w->f0d], w->f0c - w->f0d, a);
    *b = _ffix(r.x);
    *c = _ffix(r.y);
    *d = _ffix(r.z);
    return 2;
}
