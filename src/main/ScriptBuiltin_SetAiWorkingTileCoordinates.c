#include "types.h"
typedef struct { s32 f0; u8 f4, f5; } G;
extern const char gScriptBuiltinSetAiWorkingTileCoordinatesArgumentFormat[];
extern G *data_02131168;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
s32 ScriptBuiltin_SetAiWorkingTileCoordinates(void *s)
{
    s32 a, b;
    ScriptVm_ReadArguments(s, gScriptBuiltinSetAiWorkingTileCoordinatesArgumentFormat, &a, &b);
    data_02131168->f4 = a;
    data_02131168->f5 = b;
    return 2;
}
