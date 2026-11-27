#include "types.h"
extern u8 *Battle_GetContext(void);
extern s32 Battle_GetMaxScriptProgramFileSize(s32 a);
extern void *Mem_AllocHeap6(void *a);
extern void MI_CpuCopy8(void *a, void *b, s32 c);
extern void Mem_Free(void *p);
extern void *ScriptVm_CalcContextSize(s32 a, s32 b);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern void ScriptVm_BindProgram(void *a, void *b, s32 c, void *d);
extern void ScriptVm_PrepareEntryCall(void *a, void *b, s32 c);
extern void BattleScript_DispatchBuiltinOrNative(void);
extern u8 gBattleLoadedScriptEntryArgumentFormat[];
typedef struct { u8 pad[0x14]; void *data; s32 fileSize; u8 pad2[8]; u8 *battleContext; } O;
void Battle_OnAtProcessLoaded(O *request, s32 task)
{
    u8 *battleContext = request->battleContext;
    void *programData, *vmSizeBytes;
    programData = Mem_AllocHeap6((void *)Battle_GetMaxScriptProgramFileSize(task));
    MI_CpuCopy8(request->data, programData, request->fileSize);
    Mem_Free(request->data);
    request->data = 0;
    vmSizeBytes = ScriptVm_CalcContextSize(0x10, 0x400);
    *(void **)(battleContext + 0xc910) = Mem_AllocHeap6(vmSizeBytes);
    MI_CpuFill8(*(void **)(battleContext + 0xc910), 0, (s32)vmSizeBytes);
    ScriptVm_BindProgram(*(void **)(battleContext + 0xc910), programData, 0x400, BattleScript_DispatchBuiltinOrNative);
    ScriptVm_PrepareEntryCall(*(void **)(battleContext + 0xc910), gBattleLoadedScriptEntryArgumentFormat, 0);
}
