#include "types.h"
typedef struct { u8 pad[0xc]; s8 f0c, f0d; } W;
typedef struct { u8 pad[0x2d0]; W *f2d0; } S;
s32 BattleScriptNative_ClearCurvePoints(S *s)
{
    W *w = s->f2d0;
    w->f0c = 0;
    w->f0d = 0;
    return 2;
}
