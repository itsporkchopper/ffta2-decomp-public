#include "types.h"
typedef struct { u8 pad[0x208]; s32 builtinResult; } ScriptBuiltinUnitStripResultContextPrefix;
extern s32 MenuGraphics_FindNextUnmarkedUnitStripUnit(void);
s32 ScriptBuiltin_GetNextUnmarkedUnitStripUnit(ScriptBuiltinUnitStripResultContextPrefix *scriptContext)
{
    scriptContext->builtinResult = MenuGraphics_FindNextUnmarkedUnitStripUnit();
    return 2;
}
