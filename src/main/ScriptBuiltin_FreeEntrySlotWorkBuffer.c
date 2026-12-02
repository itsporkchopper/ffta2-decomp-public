#include "battle_context.h"
#include "script_vm.h"
extern BattleContext *Battle_GetContext(void);
extern void Mem_Free(void *);
s32 ScriptBuiltin_FreeEntrySlotWorkBuffer(void *vmContext, u32 functionId)
{
    if (Battle_GetContext()->entrySlotWorkBuffer != 0) {
        Mem_Free(Battle_GetContext()->entrySlotWorkBuffer);
        Battle_GetContext()->entrySlotWorkBuffer = 0;
    }
    return 2;
}
