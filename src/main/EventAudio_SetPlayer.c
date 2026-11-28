#include "types.h"
extern u32 gEventScriptState[];
void EventAudio_SetPlayer(u32 i, u32 player)
{
    gEventScriptState[i] = player;
}
