#include "snd_command_state.h"
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
u32 SND_IsFinishedCommandTag(u32 commandTag) {
    u32 interruptState;
    u32 finishedTag;
    interruptState = OS_DisableInterrupts();
    finishedTag = gSndCommandState.finishedCommandTag;
    if (commandTag > finishedTag) {
        if ((commandTag - finishedTag) < 0x80000000) commandTag = 0; else commandTag = 1;
    } else {
        commandTag = (finishedTag - commandTag) < 0x80000000;
    }
    OS_RestoreInterrupts(interruptState);
    return commandTag;
}
