#include "battle_context.h"
#include "script_vm.h"
extern BattleContext *Battle_GetContext(void);
s32 ScriptBuiltin_ClearUnitBattleScriptExtraArgument(void *vmContext, u32 functionId)
{
    Battle_GetContext()->tilesMovedThisTurn = 0;
    return 2;
}
