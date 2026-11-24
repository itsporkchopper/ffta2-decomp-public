#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char data_0211dc88[];
extern u32 _fflt(s32);
typedef struct { u32 x, y, z, w; } E;
typedef struct { u8 pad[0xc]; s8 f0c, f0d, p[2]; E e[1]; } W;
typedef struct { u8 pad[0x208]; s32 f208; u8 pad2[0xc4]; W *f2d0; } S;
s32 BattleScriptNative_AddCurvePoint(S *s)
{
    s32 a, b, c;
    W *w = s->f2d0;
    ScriptVm_ReadArguments(s, data_0211dc88, &a, &b, &c);
    w->e[w->f0c].x = _fflt(a);
    w->e[w->f0c].y = _fflt(b);
    w->e[w->f0c].z = _fflt(c);
    w->f0c++;
    s->f208 = w->f0c;
    return 2;
}
