#include "script_vm_native.h"
#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; u8 pad2[0xc8]; s32 f2d4; u8 f2d8; } S;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gScriptBuiltinGetMapDimensionsArgumentFormat[];
extern void Map_GetTileDimensions(u8 *, u8 *);
s32 ScriptBuiltin_GetMapDimensions(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    u8 b1, b0;
    s32 *p, *q;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinGetMapDimensionsArgumentFormat, &p, &q);
    Map_GetTileDimensions(&b1, &b0);
    *p = b1;
    *q = b0;
    return 2;
}
