#include "snd_command_state.h"
extern void DC_InvalidateRange(void *, u32);
u32 SNDi_GetFinishedCommandTag(void) {
    DC_InvalidateRange(gSndSharedWork, 4);
    return gSndSharedWork->finishedCommandTag;
}
