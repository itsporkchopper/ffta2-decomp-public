#include "types.h"
typedef struct { u32 *ipcArguments; u8 pad4[0x1c - 4]; u32 sourceAddress; u32 destinationAddress; u32 remainingByteCount; u32 f28; u32 commandId; u32 requestAttemptLimit; u32 transferMode; u32 completionCallbackAddress; u32 callbackArgument; u8 pad40[0x104 - 0x40]; u32 requestThread; u32 f108; u32 requestWaitQueueHead; u32 requestWaitQueueTail; u32 f114; } CardStreamRequestStatePrefixView;
extern CardStreamRequestStatePrefixView gCardCommonAndThreadStack;
extern struct { u32 f0; u32 f4; } gOsThreadInfo;
extern void OSi_ReferSymbol(u32);
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern void OS_SleepThread(u32 *);
extern void CARDi_SetTask(void *);
extern void CARDi_RequestStreamCommandCore(CardStreamRequestStatePrefixView *);
BOOL CARDi_RequestStreamCommand(u32 sourceAddress, u32 destinationAddress, u32 byteCount, u32 completionCallbackAddress, u32 callbackArgument, s32 asynchronous, u32 commandId, u32 requestAttemptLimit, u32 transferMode) {
    CardStreamRequestStatePrefixView *cardState = (CardStreamRequestStatePrefixView *)(u32)&gCardCommonAndThreadStack;
    u32 interruptState;
    OSi_ReferSymbol(0x02000bc4);
    interruptState = OS_DisableInterrupts();
    while (cardState->f114 & 4) {
        OS_SleepThread(&cardState->requestWaitQueueHead);
    }
    cardState->f114 |= 4;
    cardState->completionCallbackAddress = completionCallbackAddress;
    cardState->callbackArgument = callbackArgument;
    OS_RestoreInterrupts(interruptState);
    cardState->sourceAddress = sourceAddress;
    cardState->destinationAddress = destinationAddress;
    cardState->remainingByteCount = byteCount;
    cardState->commandId = commandId;
    cardState->requestAttemptLimit = requestAttemptLimit;
    cardState->transferMode = transferMode;
    if (asynchronous != 0) {
        CARDi_SetTask(CARDi_RequestStreamCommandCore);
        return 1;
    }
    gCardCommonAndThreadStack.requestThread = gOsThreadInfo.f4;
    CARDi_RequestStreamCommandCore(cardState);
    return *cardState->ipcArguments == 0;
}
