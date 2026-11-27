#include "types.h"
typedef struct { s32 f0; u8 f4, f5; } G;
extern const char gScriptBuiltinGetAiWorkingTileCoordinatesArgumentFormat[];
extern G *data_02131168;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
s32 ScriptBuiltin_GetAiWorkingTileCoordinates(void *s)
{
    s32 *a, *b;
    ScriptVm_ReadArguments(s, gScriptBuiltinGetAiWorkingTileCoordinatesArgumentFormat, &a, &b);
    *a = data_02131168->f4;
    *b = data_02131168->f5;
    return 2;
}
