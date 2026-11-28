#include "types.h"
typedef struct { u8 pad[0x208]; s32 scriptResult; } ScriptVmResultPrefixView;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern s32 Battle_GetContext(void);
extern const char gScriptBuiltinRecordUnitTurnStartArgumentFormat[];
extern void Unit_IncrementTurnStartCount(s32);
s32 ScriptBuiltin_RecordUnitTurnStart(void *vmContext, u32 functionId)
{
    ScriptVmResultPrefixView *scriptVm = vmContext;
    s32 unit;
    ScriptVm_ReadArguments(scriptVm, gScriptBuiltinRecordUnitTurnStartArgumentFormat, &unit);
    Unit_IncrementTurnStartCount(unit);
    *(u32 *)(Battle_GetContext() + 0xc930) &= ~8;
    *(u16 *)(Battle_GetContext() + 0xc93e) = 0;
    return 2;
}
