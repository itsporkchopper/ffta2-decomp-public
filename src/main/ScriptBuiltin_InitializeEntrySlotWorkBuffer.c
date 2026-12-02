#include "battle_context.h"
#include "script_vm.h"
extern BattleContext *Battle_GetContext(void);
extern void Mem_Free(void *);
extern void *Mem_AllocHeap6OrHeap5Tail(s32);
extern void MI_CpuFill8(void *, s32, s32);
s32 ScriptBuiltin_InitializeEntrySlotWorkBuffer(void *vmContext, u32 functionId)
{
    if ((*(u8 * *)&Battle_GetContext()->entrySlotWorkBuffer) != 0) Mem_Free((*(u8 * *)&Battle_GetContext()->entrySlotWorkBuffer));
    (*(u8 * *)&Battle_GetContext()->entrySlotWorkBuffer) = Mem_AllocHeap6OrHeap5Tail(0x38);
    MI_CpuFill8((*(u8 * *)&Battle_GetContext()->entrySlotWorkBuffer), 0, 0x38);
    return 2;
}
