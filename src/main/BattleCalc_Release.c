#include "types.h"
#include "script_vm.h"
typedef struct { u32 fileHandle, dataAddress; } E;
typedef struct { E e[5]; u8 pad[0x10]; ScriptVm *vm; u8 pad2[0xa]; s8 referenceCount; } BattleCalcRuntime;
extern void FileEntry_Close(u32 slot);
extern void Mem_Free(u32 ptr);
extern void BattleScript_ReleaseRuntime(void *scriptRuntime);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
void BattleCalc_Release(BattleCalcRuntime *calcRuntime)
{
    s32 i;
    calcRuntime->referenceCount = calcRuntime->referenceCount - 1;
    if (calcRuntime->referenceCount != 0) return;
    if (calcRuntime->vm != 0) ScriptVm_Destroy(calcRuntime->vm);
    i = 0;
    goto cond;
body:
    if (calcRuntime->e[i].fileHandle != 0) FileEntry_Close(calcRuntime->e[i].fileHandle);
    if (calcRuntime->e[i].dataAddress != 0) Mem_Free(calcRuntime->e[i].dataAddress);
    i++;
cond:
    if (i < 5) goto body;
    BattleScript_ReleaseRuntime((u8 *)calcRuntime + 0x28);
    MI_CpuFill8(calcRuntime, 0, 0x88);
}
