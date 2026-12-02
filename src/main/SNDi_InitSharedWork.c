#include "snd_command_state.h"
extern void DC_FlushRange(void *, u32);
void SNDi_InitSharedWork(SndSharedWorkBuffer *sharedWork) {
    s32 i;
    s32 j;
    sharedWork->playerStatus = 0;
    sharedWork->stateHalfwords[0] = 0;
    sharedWork->stateHalfwords[1] = 0;
    sharedWork->finishedCommandTag = 0;
    for (i = 0; i < 16; i++) {
        sharedWork->players[i].tick = 0;
        for (j = 0; j < 16; j++) {
            sharedWork->players[i].variables[j] = -1;
        }
    }
    for (j = 0; j < 16; j++) {
        sharedWork->globalVariables[j] = -1;
    }
    DC_FlushRange(sharedWork, sizeof(*sharedWork));
}
