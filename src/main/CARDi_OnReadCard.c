#include "types.h"
typedef struct { u32 *ipcArguments; u8 pad4[0x18]; u32 sourceAddress; u32 destinationAddress; u32 remainingByteCount; u32 dmaChannel; u8 pad2c[0xc]; void (*completionCallback)(u32); u32 callbackArgument; u8 pad40[4]; u32 workerThreadBase; u8 pad48[0x10c - 0x48]; u32 requestWaitQueueHead; u8 pad110[4]; u32 f114; } CardRomCompletionStatePrefixView;
extern CardRomCompletionStatePrefixView gCardCommonAndThreadStack;
extern void MI_StopDma(u32);
extern void OS_DisableIrqMask(u32);
extern void OS_ResetRequestIrqMask(u32);
extern void CARDi_ReadRomIDCore(void);
extern void CARDi_CheckPulledOutCore(void);
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern void OS_WakeupThread(void *);
extern void OS_WakeupThreadDirect(void *);
extern void CARDi_SetCardDma(void);
void CARDi_OnReadCard(void) {
    void *cardState;
    void (*completionCallback)(u32);
    u32 callbackArgument;
    u32 interruptState;
    u32 hasRemainingBytes;
    MI_StopDma(gCardCommonAndThreadStack.dmaChannel);
    cardState = &gCardCommonAndThreadStack;
    ((CardRomCompletionStatePrefixView *)cardState)->sourceAddress += 0x200;
    ((CardRomCompletionStatePrefixView *)cardState)->destinationAddress += 0x200;
    hasRemainingBytes = ((((CardRomCompletionStatePrefixView *)cardState)->remainingByteCount -= 0x200) != 0) ? 1 : 0;
    if (hasRemainingBytes == 0) {
        OS_DisableIrqMask(0x80000);
        OS_ResetRequestIrqMask(0x80000);
        cardState = &gCardCommonAndThreadStack;
        CARDi_ReadRomIDCore();
        CARDi_CheckPulledOutCore();
        *((CardRomCompletionStatePrefixView *)cardState)->ipcArguments = 0;
        completionCallback = ((CardRomCompletionStatePrefixView *)cardState)->completionCallback;
        callbackArgument = ((CardRomCompletionStatePrefixView *)cardState)->callbackArgument;
        interruptState = OS_DisableInterrupts();
        ((CardRomCompletionStatePrefixView *)cardState)->f114 &= ~0x4c;
        OS_WakeupThread(&((CardRomCompletionStatePrefixView *)cardState)->requestWaitQueueHead);
        if (((CardRomCompletionStatePrefixView *)cardState)->f114 & 0x10) {
            OS_WakeupThreadDirect(&((CardRomCompletionStatePrefixView *)cardState)->workerThreadBase);
        }
        OS_RestoreInterrupts(interruptState);
        if (completionCallback != 0) {
            completionCallback(callbackArgument);
        }
    } else {
        CARDi_SetCardDma();
    }
}
