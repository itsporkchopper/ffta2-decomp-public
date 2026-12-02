#include "battle_context.h"
typedef struct { u8 pad[0xc]; void (*f)(s32); } TaskYieldPrefixView;
#include "script_vm.h"
extern BattleContext *Battle_GetContext(void);
extern const char gScriptBuiltinCallSpCalcEntryArgumentFormat[];
extern s32 BattleCalc_RunSpCalcProgram(s32, TaskYieldPrefixView *);
s32 ScriptBuiltin_CallSpCalcEntry(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    s32 a;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinCallSpCalcEntryArgumentFormat, &a);
    vmView->intResult = BattleCalc_RunSpCalcProgram(a, (*(TaskYieldPrefixView * *)&Battle_GetContext()->task));
    return 2;
}
