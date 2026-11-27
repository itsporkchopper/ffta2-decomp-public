#include "types.h"
typedef struct { u8 pad[0x208]; s32 scriptResult; } ScriptVmResultPrefixView;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern s32 Battle_GetContext(void);
extern const char data_0211c63c[];
extern void Unit_GetReplacementChanceAndStockRecordId(s32, u8 *, u8 *);
s32 ScriptBuiltin_GetReplacementStockRecordId(ScriptVmResultPrefixView *scriptVm)
{
    s32 unit;
    u8 replacementChance, replacementStockRecordId;
    ScriptVm_ReadArguments(scriptVm, data_0211c63c, &unit);
    Unit_GetReplacementChanceAndStockRecordId(unit, &replacementChance, &replacementStockRecordId);
    scriptVm->scriptResult = replacementStockRecordId;
    return 2;
}
