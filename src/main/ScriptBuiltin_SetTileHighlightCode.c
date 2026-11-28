#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern s32 Battle_GetContext(void);
extern const char gScriptBuiltinSetTileHighlightCodeArgumentFormat[];
extern void Map_SetTileHighlightCode(s32, s32, s32);
extern void Map_SetTileHighlightDrawingEnabled(s32);
s32 ScriptBuiltin_SetTileHighlightCode(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    s32 a, b, c;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinSetTileHighlightCodeArgumentFormat, &a, &b, &c);
    Map_SetTileHighlightCode((u8)b, (u8)c, (u8)a);
    Map_SetTileHighlightDrawingEnabled(1);
    return 2;
}
