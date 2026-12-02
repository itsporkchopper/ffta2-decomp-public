#include "types.h"
#include "script_vm.h"
typedef struct { ScriptVm *scriptVmContext; s32 scriptId; u32 f8; } O;
typedef struct { u8 pad[8]; O *f8; } Task;
extern u32 Mem_AllocHeap5(u32);
extern u32 BattleScript_LoadLowScriptBlocking(s32, void *, Task *);
extern ScriptVm *BattleScript_CreateVmContextWithAllocator(u32, void *);
void BattleScript_LoadRuntimeTask(Task *self)
{
    O *o = self->f8;
    u32 scriptData = BattleScript_LoadLowScriptBlocking((s16)o->scriptId, Mem_AllocHeap5, self);
    if (scriptData != 0) {
        ScriptVm *vmContext = BattleScript_CreateVmContextWithAllocator(scriptData, Mem_AllocHeap5);
        o->scriptVmContext = vmContext;
        vmContext->clientContext = o;
    }
    o->f8 = 0;
}
