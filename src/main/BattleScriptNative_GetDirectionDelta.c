#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gBattleScriptGetDirectionDeltaArgumentFormat[];
s32 BattleScriptNative_GetDirectionDelta(void *s)
{
    s32 a;
    s32 *b, *c;
    ScriptVm_ReadArguments(s, gBattleScriptGetDirectionDeltaArgumentFormat, &a, &b, &c);
    switch (a) {
    case 0: *b = 0; *c = 1; break;
    case 1: *b = -1; *c = 0; break;
    case 2: *b = 1; *c = 0; break;
    case 3: *b = 0; *c = -1; break;
    default: *b = 0; *c = 0; break;
    }
    return 2;
}
