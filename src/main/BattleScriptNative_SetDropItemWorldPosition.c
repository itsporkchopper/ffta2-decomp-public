#include "types.h"
#include "script_vm.h"
extern const char gBattleScriptSetDropItemWorldPositionArgumentFormat[];
typedef struct { u8 pad[0x10]; u16 worldX, worldHeight, worldZ; } DropItemInstanceAccess;
s32 BattleScriptNative_SetDropItemWorldPosition(void *vm, u32 functionId)
{
    DropItemInstanceAccess *instance;
    s32 worldX, worldHeight, worldZ;
    ScriptVm_ReadArguments(vm, gBattleScriptSetDropItemWorldPositionArgumentFormat, &instance, &worldX, &worldHeight, &worldZ);
    instance->worldX = worldX;
    instance->worldHeight = worldHeight;
    instance->worldZ = worldZ;
    return 2;
}
