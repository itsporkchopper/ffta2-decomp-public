#include "types.h"
typedef struct { u8 p0[0x10]; u8 f10[8]; } X;
typedef struct { u8 p0[0x1a]; u16 highlightTileCount; } MapHighlightStatePrefixView;
typedef struct { u8 highlightCode : 4; } MapHighlightCodeCellView;
extern MapHighlightStatePrefixView *gMapControl;
extern s32 Map_IsLoaded();
extern MapHighlightCodeCellView *Map_GetTileByteGridCell();
void Map_SetTileHighlightCode(s32 tileX, s32 tileY, u8 highlightCode)
{
    MapHighlightCodeCellView *codeCell;
    s32 currentCode;
    if (Map_IsLoaded() == 0) return;
    codeCell = Map_GetTileByteGridCell((u8 *)gMapControl + 0x10, tileX, tileY);
    if (codeCell == 0) return;
    currentCode = codeCell->highlightCode;
    if (currentCode == highlightCode) return;
    if (currentCode == 0) {
        gMapControl->highlightTileCount++;
    } else if (highlightCode == 0) {
        gMapControl->highlightTileCount--;
    }
    codeCell->highlightCode = highlightCode;
}
