#include "types.h"
typedef struct { u32 resultCode; u32 backupType; u32 f8; u32 sourceAddress; u32 destinationAddress; u32 byteCount; } CardBackupIdentifyIpcArgumentPrefixView;
typedef struct { CardBackupIdentifyIpcArgumentPrefixView *ipcArguments; u8 pad4[0x38 - 4]; void (*completionCallback)(u32); u32 callbackArgument; u32 f40; u32 workerThreadStorage[0x30]; u32 requestThread; u32 f108; u32 requestWaitQueueHead; u32 requestWaitQueueTail; u32 f114; u8 pad118[8]; u32 transferBufferBase; } CardBackupIdentificationCommonStatePrefixView;
extern CardBackupIdentificationCommonStatePrefixView gCardCommonAndThreadStack;
extern struct { u32 f0; u32 f4; } gOsThreadInfo;
extern void OSi_ReferSymbol(u32);
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern void OS_Terminate(void);
extern void OS_SleepThread(u32 *);
extern void OS_WakeupThread(u32 *);
extern void OS_WakeupThreadDirect(u32 *);
extern void CARD_CheckEnabled(void);
extern void CARDi_IdentifyBackupCore(u32);
extern s32 CARDi_Request(CardBackupIdentificationCommonStatePrefixView *, u32, u32);
BOOL CARD_IdentifyBackup(u32 backupType) {
    CardBackupIdentificationCommonStatePrefixView *cardState = (CardBackupIdentificationCommonStatePrefixView *)(u32)&gCardCommonAndThreadStack;
    u32 requestInterruptState;
    u32 completionInterruptState;
    u32 callbackArgument;
    void (*completionCallback)(u32);
    OSi_ReferSymbol(0x02000bc4);
    if (backupType == 0) {
        OS_Terminate();
    }
    CARD_CheckEnabled();
    requestInterruptState = OS_DisableInterrupts();
    while (cardState->f114 & 4) {
        OS_SleepThread(&cardState->requestWaitQueueHead);
    }
    cardState->f114 |= 4;
    cardState->completionCallback = 0;
    cardState->callbackArgument = 0;
    OS_RestoreInterrupts(requestInterruptState);
    CARDi_IdentifyBackupCore(backupType);
    gCardCommonAndThreadStack.requestThread = gOsThreadInfo.f4;
    CARDi_Request(cardState, 2, 1);
    cardState->ipcArguments->sourceAddress = 0;
    cardState->ipcArguments->destinationAddress = (u32)&cardState->transferBufferBase;
    cardState->ipcArguments->byteCount = 1;
    CARDi_Request(cardState, 6, 1);
    completionCallback = cardState->completionCallback;
    callbackArgument = cardState->callbackArgument;
    completionInterruptState = OS_DisableInterrupts();
    cardState->f114 &= ~0x4c;
    OS_WakeupThread(&cardState->requestWaitQueueHead);
    if (cardState->f114 & 0x10) {
        OS_WakeupThreadDirect(cardState->workerThreadStorage);
    }
    OS_RestoreInterrupts(completionInterruptState);
    if (completionCallback != 0) {
        completionCallback(callbackArgument);
    }
    return cardState->ipcArguments->resultCode == 0;
}
