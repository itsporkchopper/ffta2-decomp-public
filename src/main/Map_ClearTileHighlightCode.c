#include "types.h"
extern void Map_SetTileHighlightCode();
void Map_ClearTileHighlightCode(s32 a, s32 b)
{
    Map_SetTileHighlightCode(a, b, 0);
}
