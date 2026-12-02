#include "types.h"
#include "script_vm.h"
extern s32 Battle_GetContext(void);
extern const char gScriptBuiltinSetTileHighlightCodeArgumentFormat[];
extern void Map_SetTileHighlightCode(s32, s32, s32);
extern void Map_SetTileHighlightDrawingEnabled(s32);
s32 ScriptBuiltin_SetTileHighlightCode(void *vmContext, u32 functionId)
{
    s32 a, b, c;
    ScriptVm_ReadArguments(vmContext, gScriptBuiltinSetTileHighlightCodeArgumentFormat, &a, &b, &c);
    Map_SetTileHighlightCode((u8)b, (u8)c, (u8)a);
    Map_SetTileHighlightDrawingEnabled(1);
    return 2;
}
