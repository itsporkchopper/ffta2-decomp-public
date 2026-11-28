#include "types.h"
extern void ScriptVm_ReadArguments(void *, const void *, ...);
extern void *Battle_GetUnitTable(void);
extern u32 Unit_GetBattleSlotProperty(void *, u32);
extern const u8 gScriptBuiltinFindUnitAtTileExceptArgumentFormat[];
s32 ScriptBuiltin_FindUnitAtTileExcept(void *vmContext, u32 functionId)
{
    u8 *self = vmContext;
    u32 sc, s8;
    void *s4;
    void **tab = Battle_GetUnitTable();
    s32 i;
    ScriptVm_ReadArguments(self, gScriptBuiltinFindUnitAtTileExceptArgumentFormat, &s4, &sc, &s8);
    *(void **)(self + 0x208) = 0;
    i = 0;
    goto cond;
body:
    if (tab[i] != 0 && tab[i] != s4) {
        if (sc == Unit_GetBattleSlotProperty(tab[i], 0x2e)) {
            if (s8 == Unit_GetBattleSlotProperty(tab[i], 0x2f)) {
                *(void **)(self + 0x208) = tab[i];
                goto end;
            }
        }
    }
    i++;
cond:
    if (i < 0x12) goto body;
end:
    return 2;
}
