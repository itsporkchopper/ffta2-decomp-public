#include "snd_command_state.h"
extern SndCommandSlot *const gSndWaitingCommandLists[SND_WAITING_LIST_SLOTS];
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern void OS_SpinWait(u32);
extern u32 SNDi_GetFinishedCommandTag(void);
SndCommandSlot *SND_RecvCommandReply(u32 flag) {
    u32 interruptState;
    SndCommandSlot *commandList;
    SndCommandSlot *commandListTail;
    s32 readIndex;
    s32 nextReadIndex;
    SndCommandSlot **tb;
    interruptState = OS_DisableInterrupts();
    if (flag & 1) {
        if (gSndCommandState.finishedCommandTag == SNDi_GetFinishedCommandTag()) {
            do {
                OS_RestoreInterrupts(interruptState);
                OS_SpinWait(100);
                interruptState = OS_DisableInterrupts();
            } while (gSndCommandState.finishedCommandTag == SNDi_GetFinishedCommandTag());
        }
    } else {
        if (gSndCommandState.finishedCommandTag == SNDi_GetFinishedCommandTag()) {
            OS_RestoreInterrupts(interruptState);
            return 0;
        }
    }
    readIndex = gSndCommandState.waitingListReadIndex;
    commandList = gSndWaitingCommandLists[readIndex];
    nextReadIndex = readIndex + 1;
    gSndCommandState.waitingListReadIndex = nextReadIndex;
    if (nextReadIndex > SND_WAITING_LIST_CAPACITY) gSndCommandState.waitingListReadIndex = 0;
    commandListTail = commandList;
    if (commandList->next != 0) {
        do {
            commandListTail = commandListTail->next;
        } while (commandListTail->next != 0);
    }
    if (gSndCommandState.freeListTail != 0) gSndCommandState.freeListTail->next = commandList;
    else gSndCommandState.freeListHead = commandList;
    gSndCommandState.freeListTail = commandListTail;
    gSndCommandState.waitingListCount = gSndCommandState.waitingListCount - 1;
    gSndCommandState.finishedCommandTag = gSndCommandState.finishedCommandTag + 1;
    OS_RestoreInterrupts(interruptState);
    return commandList;
}
