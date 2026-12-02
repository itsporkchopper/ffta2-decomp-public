#include "types.h"
#include "script_vm.h"
extern s32 Battle_GetContext(void);
extern const char gScriptBuiltinGetReplacementStockRecordIdArgumentFormat[];
extern void Unit_GetReplacementChanceAndStockRecordId(s32, u8 *, u8 *);
s32 ScriptBuiltin_GetReplacementStockRecordId(void *vmContext, u32 functionId)
{
    ScriptVm *scriptVm = vmContext;
    s32 unit;
    u8 replacementChance, replacementStockRecordId;
    ScriptVm_ReadArguments(scriptVm, gScriptBuiltinGetReplacementStockRecordIdArgumentFormat, &unit);
    Unit_GetReplacementChanceAndStockRecordId(unit, &replacementChance, &replacementStockRecordId);
    scriptVm->intResult = replacementStockRecordId;
    return 2;
}
