#include "types.h"
typedef struct { u8 pad0[0x1c]; u32 sourceAddress; u32 destinationAddress; u32 remainingByteCount; u32 dmaChannel; u8 pad2c[0xc]; u32 completionCallbackAddress; u32 callbackArgument; u8 pad40[0x104 - 0x40]; void *requestThread; u8 pad108[0x10c - 0x108]; u8 requestWaitQueue[8]; u32 f114; } CardRomReadStatePrefixView;
extern CardRomReadStatePrefixView gCardCommonAndThreadStack;
extern u8 gCardRomState[];
extern struct { u32 f0; } gCardRomBaseOffset;
extern u32 gOsThreadInfo[];
extern void CARD_CheckEnabled(void);
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern void OS_SleepThread(void *);
extern void MI_StopDma(u32);
extern BOOL CARDi_TryReadCardDma(void *);
extern void CARD_WaitRomAsync(void);
extern void CARDi_SetTask(void *);
extern void CARDi_ReadRomSyncCore(void *);
void CARDi_ReadRom(u32 dmaChannel, u32 romOffset, u32 destinationAddress, u32 byteCount, u32 completionCallbackAddress, u32 callbackArgument, u32 asynchronous) {
    u8 *romState = gCardRomState;
    CardRomReadStatePrefixView *cardState = &gCardCommonAndThreadStack;
    u32 interruptState;
    CARD_CheckEnabled();
    interruptState = OS_DisableInterrupts();
    goto cond;
body:
    OS_SleepThread(cardState->requestWaitQueue);
cond:
    if ((((volatile CardRomReadStatePrefixView *)cardState)->f114 & 4) != 0) goto body;
    cardState->f114 |= 4;
    cardState->completionCallbackAddress = completionCallbackAddress;
    cardState->callbackArgument = callbackArgument;
    OS_RestoreInterrupts(interruptState);
    cardState->dmaChannel = dmaChannel;
    cardState->destinationAddress = destinationAddress;
    cardState->sourceAddress = romOffset + gCardRomBaseOffset.f0;
    cardState->remainingByteCount = byteCount;
    if (dmaChannel <= 3) {
        MI_StopDma(dmaChannel);
    }
    if (CARDi_TryReadCardDma(romState) != 0) {
        if (asynchronous != 0) return;
        CARD_WaitRomAsync();
        return;
    }
    if (asynchronous != 0) {
        CARDi_SetTask((void *)CARDi_ReadRomSyncCore);
        return;
    }
    cardState->requestThread = (void *)gOsThreadInfo[1];
    CARDi_ReadRomSyncCore(cardState);
}
