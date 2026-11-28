#include "types.h"
extern u8 *Battle_GetContext(void);
extern void ScriptVm_ReadArguments(void *, const void *, ...);
extern u32 UnitActor_FindUnitAtTile(u8 *, u8, u8);
extern const u8 gScriptBuiltinFindUnitAtTileArgumentFormat[];
s32 ScriptBuiltin_FindUnitAtTile(void *vmContext, u32 functionId)
{
    u8 *self = vmContext;
    u32 a;
    u32 b;
    ScriptVm_ReadArguments(self, gScriptBuiltinFindUnitAtTileArgumentFormat, &a, &b);
    *(u32 *)(self + 0x208) = UnitActor_FindUnitAtTile(Battle_GetContext() + 0x9db8, a, b);
    return 2;
}
