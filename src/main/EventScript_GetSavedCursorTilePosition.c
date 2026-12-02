#include "event_script_runtime_state.h"
void EventScript_GetSavedCursorTilePosition(u8 *tileXOut, u8 *tileYOut)
{
    if (tileXOut != 0) *tileXOut = gEventScriptState.savedCursorTileX;
    if (tileYOut != 0) *tileYOut = gEventScriptState.savedCursorTileY;
}
