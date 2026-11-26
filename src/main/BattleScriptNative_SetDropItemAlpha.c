#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gBattleScriptSetDropItemAlphaArgumentFormat[];
typedef struct { u8 pad[0x2e]; u8 alpha; } DropItemInstanceAccess;
s32 BattleScriptNative_SetDropItemAlpha(void *vm)
{
    DropItemInstanceAccess *instance;
    s32 alpha;
    ScriptVm_ReadArguments(vm, gBattleScriptSetDropItemAlphaArgumentFormat, &instance, &alpha);
    instance->alpha = alpha;
    return 2;
}
