#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gBattleScriptGetDirectionDeltaArgumentFormat[];
s32 BattleScriptNative_GetDirectionDelta(void *vm, u32 functionId)
{
    s32 directionCode;
    s32 *b, *c;
    ScriptVm_ReadArguments(vm, gBattleScriptGetDirectionDeltaArgumentFormat, &directionCode, &b, &c);
    switch (directionCode) {
    case 0: *b = 0; *c = 1; break;
    case 1: *b = -1; *c = 0; break;
    case 2: *b = 1; *c = 0; break;
    case 3: *b = 0; *c = -1; break;
    default: *b = 0; *c = 0; break;
    }
    return 2;
}
