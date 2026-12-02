#include "event_script_runtime_state.h"
void EventAudio_SetPlayer(u32 playerIndex, u32 player)
{
    gEventScriptState.audioPlayerAddresses[playerIndex] = player;
}
