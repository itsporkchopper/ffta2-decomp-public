#pragma opt_loop_invariants off
#include "types.h"
typedef struct { u32 resultCode; u32 backupType; u32 f8; u32 sourceAddress; u32 destinationAddress; u32 byteCount; } CardStreamIpcArgumentPrefixView;
typedef struct { CardStreamIpcArgumentPrefixView *ipcArguments; u8 pad4[0x18]; u32 sourceAddress; u32 destinationAddress; u32 remainingByteCount; u32 f28; u32 commandId; u32 requestAttemptLimit; u32 transferMode; void (*completionCallback)(u32); u32 callbackArgument; u32 f40; u32 workerThreadStorage[0x30]; u32 f104; u32 f108; u32 requestWaitQueueHead; u32 requestWaitQueueTail; u32 f114; u8 pad118[8]; u8 transferBufferBase[1]; } CardStreamCommandStatePrefixView;
extern void OSi_ReferSymbol(u32);
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern void OS_WakeupThread(u32 *);
extern void OS_WakeupThreadDirect(u32 *);
extern u32 CARD_GetBackupSectorSize(void);
extern void DC_InvalidateRange(u8 *, u32);
extern void MI_CpuCopy8(u32, u32, u32);
extern void DC_FlushRange(u8 *, u32);
extern void DC_WaitWriteBufferEmpty(void);
extern s32 CARDi_Request(CardStreamCommandStatePrefixView *, u32, u32);
void CARDi_RequestStreamCommandCore(CardStreamCommandStatePrefixView *cardState) {
    // DECL_BEGIN
    u32 transferMode;
    u32 interruptState;
    u32 maximumChunkByteCount;
    u32 callbackArgument;
    u32 requestAttemptLimit;
    s32 chunkByteCount;
    u8 *stagingBuffer;
    void (*completionCallback)(u32);
    u32 commandId;
    // DECL_END
    commandId = cardState->commandId;
    transferMode = cardState->transferMode;
    requestAttemptLimit = cardState->requestAttemptLimit;
    maximumChunkByteCount = 0x100;
    OSi_ReferSymbol(0x02000bc4);
    if (commandId == 0xb) {
        maximumChunkByteCount = CARD_GetBackupSectorSize();
    }
    stagingBuffer = cardState->transferBufferBase;
    for (;;) {
        chunkByteCount = cardState->remainingByteCount;
        if (maximumChunkByteCount < chunkByteCount) chunkByteCount = maximumChunkByteCount;
        cardState->ipcArguments->byteCount = chunkByteCount;
        if (cardState->f114 & 0x40) {
            ((volatile CardStreamCommandStatePrefixView *)cardState)->f114 &= ~0x40;
            cardState->ipcArguments->resultCode = 7;
            break;
        }
        switch (transferMode) {
        case 0:
            DC_InvalidateRange(stagingBuffer, chunkByteCount);
            cardState->ipcArguments->sourceAddress = cardState->sourceAddress;
            cardState->ipcArguments->destinationAddress = (u32)stagingBuffer;
            break;
        case 1:
        case 2:
            MI_CpuCopy8(cardState->sourceAddress, (u32)stagingBuffer, chunkByteCount);
            DC_FlushRange(stagingBuffer, chunkByteCount);
            DC_WaitWriteBufferEmpty();
            cardState->ipcArguments->sourceAddress = (u32)stagingBuffer;
            cardState->ipcArguments->destinationAddress = cardState->destinationAddress;
            break;
        case 3:
            cardState->ipcArguments->sourceAddress = cardState->sourceAddress;
            cardState->ipcArguments->destinationAddress = cardState->destinationAddress;
            break;
        }
        if (CARDi_Request(cardState, commandId, requestAttemptLimit) == 0) break;
        if (transferMode == 2) {
            if (CARDi_Request(cardState, 9, 1) != 0) {
            } else {
                break;
            }
        } else if (transferMode == 0) {
            MI_CpuCopy8((u32)stagingBuffer, cardState->destinationAddress, chunkByteCount);
        }
        cardState->sourceAddress += chunkByteCount;
        cardState->destinationAddress += chunkByteCount;
        cardState->remainingByteCount -= chunkByteCount;
        if (cardState->remainingByteCount == 0) break;
    }
    completionCallback = cardState->completionCallback;
    callbackArgument = cardState->callbackArgument;
    interruptState = OS_DisableInterrupts();
    cardState->f114 &= ~0x4c;
    OS_WakeupThread(&cardState->requestWaitQueueHead);
    if (cardState->f114 & 0x10) {
        OS_WakeupThreadDirect(cardState->workerThreadStorage);
    }
    OS_RestoreInterrupts(interruptState);
    if (completionCallback != 0) {
        completionCallback(callbackArgument);
    }
}
