#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gBattleScriptSetUnsortedSpritePositionCallbackFlagArgumentFormat[];
typedef struct { u8 pad[0x9d94]; u32 f; } G;
extern G *Battle_GetContext(void);
s32 BattleScriptNative_SetUnsortedSpritePositionCallbackFlag(void *vm, u32 functionId)
{
    s32 a;
    ScriptVm_ReadArguments(vm, gBattleScriptSetUnsortedSpritePositionCallbackFlagArgumentFormat, &a);
    if (a != 0) {
        Battle_GetContext()->f &= ~2;
    } else {
        Battle_GetContext()->f |= 2;
    }
    return 2;
}
