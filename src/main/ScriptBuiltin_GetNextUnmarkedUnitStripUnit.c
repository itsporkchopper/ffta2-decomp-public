#include "types.h"
typedef struct { u8 pad[0x208]; s32 builtinResult; } ScriptBuiltinUnitStripResultContextPrefix;
extern s32 MenuGraphics_FindNextUnmarkedUnitStripUnit(void);
s32 ScriptBuiltin_GetNextUnmarkedUnitStripUnit(void *vmContext, u32 functionId)
{
    ScriptBuiltinUnitStripResultContextPrefix *scriptContext = vmContext;
    scriptContext->builtinResult = MenuGraphics_FindNextUnmarkedUnitStripUnit();
    return 2;
}
