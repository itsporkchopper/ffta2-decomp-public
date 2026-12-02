#include "script_vm_native.h"
#include "types.h"
#include "script_vm.h"
extern const char gScriptBuiltinGetMapDimensionsArgumentFormat[];
extern void Map_GetTileDimensions(u8 *, u8 *);
s32 ScriptBuiltin_GetMapDimensions(void *vmContext, u32 functionId)
{
    u8 mapWidthTiles, mapHeightTiles;
    s32 *mapWidthOut, *mapHeightOut;
    ScriptVm_ReadArguments(vmContext, gScriptBuiltinGetMapDimensionsArgumentFormat, &mapWidthOut, &mapHeightOut);
    Map_GetTileDimensions(&mapWidthTiles, &mapHeightTiles);
    *mapWidthOut = mapWidthTiles;
    *mapHeightOut = mapHeightTiles;
    return 2;
}
