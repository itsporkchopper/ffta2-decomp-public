#include "types.h"
extern void Map_ClearAllTileHighlightCodes(void);
extern void Map_SetTileHighlightDrawingEnabled(s32 enabled);
s32 ScriptBuiltin_ClearTileHighlights(void *vmContext, u32 functionId)
{
    Map_ClearAllTileHighlightCodes();
    Map_SetTileHighlightDrawingEnabled(0);
    return 2;
}
