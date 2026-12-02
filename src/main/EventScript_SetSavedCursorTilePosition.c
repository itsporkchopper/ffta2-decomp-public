#include "event_script_runtime_state.h"
void EventScript_SetSavedCursorTilePosition(u8 tileX, u8 tileY)
{
    gEventScriptState.savedCursorTileX = tileX;
    gEventScriptState.savedCursorTileY = tileY;
}
