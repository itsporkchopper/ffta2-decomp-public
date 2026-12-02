#include "event_script_runtime_state.h"
u32 EventAudio_GetPlayer(u32 playerIndex)
{
    return gEventScriptState.audioPlayerAddresses[playerIndex];
}
