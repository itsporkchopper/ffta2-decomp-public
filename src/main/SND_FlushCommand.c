#include "snd_command_state.h"
extern SndCommandSlot *gSndWaitingCommandLists[SND_WAITING_LIST_SLOTS];
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern u32 SND_RecvCommandReply(u32);
extern void DC_FlushRange(void *, u32);
extern s32 PXI_SendWordByFifo(u32, SndCommandSlot *, u32);
extern void SndCommand_RequestProcessing(void);
u32 SND_FlushCommand(u32 flags) {
    u32 interruptState;
    interruptState = OS_DisableInterrupts();
    if (gSndCommandState.pendingListHead == 0) {
        OS_RestoreInterrupts(interruptState);
        return 1;
    }
    if (gSndCommandState.waitingListCount >= SND_WAITING_LIST_CAPACITY) {
        if ((flags & 1) == 0) {
            OS_RestoreInterrupts(interruptState);
            return 0;
        }
        do {
            SND_RecvCommandReply(1);
        } while (gSndCommandState.waitingListCount >= SND_WAITING_LIST_CAPACITY);
        if (gSndCommandState.pendingListHead == 0) {
            OS_RestoreInterrupts(interruptState);
            return 1;
        }
    }
    DC_FlushRange(gSndCommandPool, sizeof(gSndCommandPool));
    if (PXI_SendWordByFifo(7, gSndCommandState.pendingListHead, 0) < 0) {
        if ((flags & 1) == 0) {
            OS_RestoreInterrupts(interruptState);
            return 0;
        }
        goto cond;
    body:
        OS_RestoreInterrupts(interruptState);
        SND_RecvCommandReply(0);
        interruptState = OS_DisableInterrupts();
        DC_FlushRange(gSndCommandPool, sizeof(gSndCommandPool));
        if (gSndCommandState.pendingListHead == 0) {
            OS_RestoreInterrupts(interruptState);
            return 1;
        }
    cond:
        if (gSndCommandState.waitingListCount >= SND_WAITING_LIST_CAPACITY) goto body;
        if (PXI_SendWordByFifo(7, gSndCommandState.pendingListHead, 0) < 0) goto body;
    }
    gSndWaitingCommandLists[gSndCommandState.waitingListWriteIndex] = gSndCommandState.pendingListHead;
    gSndCommandState.waitingListWriteIndex = gSndCommandState.waitingListWriteIndex + 1;
    if (gSndCommandState.waitingListWriteIndex > SND_WAITING_LIST_CAPACITY) gSndCommandState.waitingListWriteIndex = 0;
    gSndCommandState.pendingListHead = 0;
    gSndCommandState.pendingListTail = 0;
    gSndCommandState.waitingListCount = gSndCommandState.waitingListCount + 1;
    gSndCommandState.nextCommandTag = gSndCommandState.nextCommandTag + 1;
    OS_RestoreInterrupts(interruptState);
    if (flags & 2) SndCommand_RequestProcessing();
    return 1;
}
