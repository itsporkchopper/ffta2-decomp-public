#include "types.h"
typedef struct { u8 pad[0x3b]; u8 savedCursorTileX; u8 savedCursorTileY; } S;
extern S gEventScriptState;
void EventScript_GetSavedCursorTilePosition(u8 *tileXOut, u8 *tileYOut)
{
    if (tileXOut != 0) *tileXOut = gEventScriptState.savedCursorTileX;
    if (tileYOut != 0) *tileYOut = gEventScriptState.savedCursorTileY;
}
