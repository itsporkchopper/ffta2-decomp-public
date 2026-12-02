#include "battle_context.h"
#include "script_vm.h"
extern BattleContext *Battle_GetContext(void);
extern const char gScriptBuiltinGetEntrySlotFromFormationPositionArgumentFormatStorage[];
extern s32 Battle_FindEntrySlotByFormationPosition(u32, u32);
s32 ScriptBuiltin_GetEntrySlotFromFormationPosition(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    u32 formationTileX, formationTileY;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinGetEntrySlotFromFormationPositionArgumentFormatStorage, &formationTileX, &formationTileY);
    vmView->intResult = Battle_FindEntrySlotByFormationPosition((u8)formationTileX, (u8)formationTileY);
    return 2;
}
