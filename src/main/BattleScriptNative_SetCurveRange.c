#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char data_0211dc9c[];
typedef struct { u8 pad[0xc]; s8 f0c, f0d; } W;
typedef struct { u8 pad[0x2d0]; W *f2d0; } S;
s32 BattleScriptNative_SetCurveRange(S *s)
{
    s32 a, b;
    W *w = s->f2d0;
    ScriptVm_ReadArguments(s, data_0211dc9c, &a, &b);
    w->f0d = a;
    w->f0c = b + a;
    return 2;
}
