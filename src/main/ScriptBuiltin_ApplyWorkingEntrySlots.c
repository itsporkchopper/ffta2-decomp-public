#include "battle_context.h"
#include "script_vm.h"
extern BattleContext *Battle_GetContext(void);
extern void ClanPub_SetWorkingEntrySlots(void *, s32);
s32 ScriptBuiltin_ApplyWorkingEntrySlots(void *vmContext, u32 functionId)
{
    ClanPub_SetWorkingEntrySlots(Battle_GetContext()->entrySlotWorkBuffer, 6);
    return 2;
}
