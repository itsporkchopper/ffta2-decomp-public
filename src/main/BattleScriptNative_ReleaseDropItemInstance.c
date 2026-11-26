#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gBattleScriptReleaseDropItemInstanceArgumentFormat[];
extern void DropItemRenderer_ReleaseInstance(void *, s32);
typedef struct { u8 pad[0x128]; u8 f128[1]; } W;
typedef struct { u8 pad[0x2d0]; W *f2d0; } S;
s32 BattleScriptNative_ReleaseDropItemInstance(S *s)
{
    s32 a;
    W *w = s->f2d0;
    ScriptVm_ReadArguments(s, gBattleScriptReleaseDropItemInstanceArgumentFormat, &a);
    DropItemRenderer_ReleaseInstance(w->f128, a);
    return 2;
}
