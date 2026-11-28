#include "types.h"
typedef struct { u8 pad[0x3b]; u8 savedCursorTileX; u8 savedCursorTileY; } S;
extern S gEventScriptState;
void EventScript_SetSavedCursorTilePosition(u8 tileX, u8 tileY)
{
    gEventScriptState.savedCursorTileX = tileX;
    gEventScriptState.savedCursorTileY = tileY;
}
