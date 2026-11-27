#include "types.h"
typedef struct { u8 pad[0x3b]; u8 f3b; u8 f3c; } S;
extern S gEventScriptState;
void EventScript_GetSavedCursorTilePosition(u8 *a, u8 *b)
{
    if (a != 0) *a = gEventScriptState.f3b;
    if (b != 0) *b = gEventScriptState.f3c;
}
