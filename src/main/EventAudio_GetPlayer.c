#include "types.h"
extern u32 gEventScriptState[];
u32 EventAudio_GetPlayer(u32 i)
{
    return gEventScriptState[i];
}
