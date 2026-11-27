#include "types.h"
extern void Map_ClearAllTileHighlightCodes(void);
extern void Map_SetTileHighlightDrawingEnabled(s32 a);
s32 ScriptBuiltin_ClearTileHighlights(void)
{
    Map_ClearAllTileHighlightCodes();
    Map_SetTileHighlightDrawingEnabled(0);
    return 2;
}
