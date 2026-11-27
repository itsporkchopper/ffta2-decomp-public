#include "types.h"
typedef struct { u8 pad[0x3b]; u8 f3b; u8 f3c; } S;
extern S gEventScriptState;
void EventScript_SetSavedCursorTilePosition(u8 a, u8 b)
{
    gEventScriptState.f3b = a;
    gEventScriptState.f3c = b;
}
