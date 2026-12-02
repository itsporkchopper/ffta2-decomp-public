#include "snd_command_state.h"
extern void DC_InvalidateRange(void *, u32);
u32 SND_GetPlayerStatus(void) {
    DC_InvalidateRange(&gSndSharedWork->playerStatus, 4);
    return gSndSharedWork->playerStatus;
}
