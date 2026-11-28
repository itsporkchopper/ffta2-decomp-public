#include "types.h"
typedef struct { u32 *ipcArguments; u8 pad4[4]; volatile s32 resourceLockId; volatile s32 resourceLockCount; u32 resourceWaitQueueHead; u32 resourceWaitQueueTail; s32 lockedResource; u8 pad1c[0x44 - 0x1c]; u32 workerThreadStorage[0x30]; u32 f104; u32 workerThreadPriority; u32 requestWaitQueueHead; u32 requestWaitQueueTail; u32 f114; s32 instructionCacheRangeThresholdBytes; s32 dataCacheRangeThresholdBytes; } CardCommonInitializationStateView;
extern CardCommonInitializationStateView gCardCommonAndThreadStack;
extern u32 gCardIpcArgumentBuffer[];
extern u8 gCardRomBaseOffset[];
extern void MIi_CpuClearFast(u32, u32 *, u32);
extern void DC_FlushRange(u32 *, u32);
extern void MI_CpuCopy8(u32, u32, u32);
extern void OS_CreateThread(u32 *, void *, u32, u8 *, u32, u32);
extern void OS_WakeupThreadDirect(u32 *);
extern void PXI_SetFifoRecvCallback(u32, void *);
extern void CARDi_TaskThread(void);
extern void CARDi_OnFifoRecv(u32, u32, u32);
extern void CARD_Enable(u32);
static inline BOOL isNormal(void) {
    return *(vu16 *)0x027ffc40 == 2;
}
void CARDi_InitCommon(void) {
    CardCommonInitializationStateView *cardState = (CardCommonInitializationStateView *)(u32)&gCardCommonAndThreadStack;
    u32 romHeaderSourceAddress;
    cardState->resourceLockId = -3;
    cardState->resourceLockCount = 0;
    cardState->lockedResource = 0;
    cardState->ipcArguments = gCardIpcArgumentBuffer;
    MIi_CpuClearFast(0, gCardIpcArgumentBuffer, 0x60);
    DC_FlushRange(gCardIpcArgumentBuffer, 0x60);
    cardState->instructionCacheRangeThresholdBytes = -1;
    cardState->dataCacheRangeThresholdBytes = -1;
    if (!isNormal()) {
        romHeaderSourceAddress = 0x027ffe00;
        MI_CpuCopy8(romHeaderSourceAddress, romHeaderSourceAddress - 0x380, 0x160);
    }
    cardState->workerThreadPriority = 4;
    cardState->resourceWaitQueueTail = 0;
    cardState->resourceWaitQueueHead = 0;
    cardState->requestWaitQueueTail = 0;
    cardState->requestWaitQueueHead = 0;
    OS_CreateThread(cardState->workerThreadStorage, CARDi_TaskThread, 0, gCardRomBaseOffset, 0x400, cardState->workerThreadPriority);
    OS_WakeupThreadDirect(cardState->workerThreadStorage);
    PXI_SetFifoRecvCallback(0xb, CARDi_OnFifoRecv);
    if (!isNormal()) {
        CARD_Enable(1);
    }
}
