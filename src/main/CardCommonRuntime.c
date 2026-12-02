#include "types.h"

#define FIELD_OFFSET(type, field) ((u32)&((type *)0)->field)

typedef struct {
    u32 resultCode;
    u32 backupType;
    u32 cartridgeId;
    u32 sourceAddress;
    u32 destinationAddress;
    u32 byteCount;
    u32 totalSize;
    u32 sectorSize;
    u32 pageSize;
    u32 addressWidth;
    u32 programPage;
    u32 writePage;
    u32 writePageTotal;
    u32 eraseChip;
    u32 eraseChipTotal;
    u32 eraseSector;
    u32 eraseSectorTotal;
    u32 erasePage;
    u8 initialStatus;
    u8 statusAlignment[3];
    u32 capabilities;
    u8 cacheLinePadding[0x10];
} CardIpcCommandArguments;

typedef struct {
    CardIpcCommandArguments *ipcArguments;
    s32 command;
    volatile s32 resourceLockId;
    volatile s32 resourceLockCount;
    u32 resourceWaitQueue[2];
    s32 lockedResource;
    u32 sourceAddress;
    u32 destinationAddress;
    u32 remainingByteCount;
    s32 dmaChannel;
    s32 requestType;
    s32 requestRetryCount;
    s32 requestMode;
    u32 completionCallbackAddress;
    u32 callbackArgument;
    u32 taskFunctionAddress;
    u32 workerThreadStorage[0xc0 / sizeof(u32)];
    u32 *requestThread;
    u32 workerThreadPriority;
    u32 requestWaitQueue[2];
    u32 statusFlags;
    s32 instructionCacheRangeThresholdBytes;
    s32 dataCacheRangeThresholdBytes;
    u8 backupPageCache[0x100];
} CardCommonState;

typedef struct {
    u32 enabled;
    u8 ipcArgumentAlignment[0x1c];
    CardIpcCommandArguments ipcArguments;
    CardCommonState commonState;
    u8 workerStack[0x400];
} CardCommonRuntimeStorage;

typedef char CardCommonArgumentSize[(sizeof(CardIpcCommandArguments) == 0x60) ? 1 : -1];
typedef char CardCommonStateSize[(sizeof(CardCommonState) == 0x220) ? 1 : -1];
typedef char CardCommonThreadOffset[(FIELD_OFFSET(CardCommonState, workerThreadStorage) == 0x44) ? 1 : -1];
typedef char CardCommonCacheOffset[(FIELD_OFFSET(CardCommonState, backupPageCache) == 0x120) ? 1 : -1];
typedef char CardCommonStackOffset[(FIELD_OFFSET(CardCommonRuntimeStorage, workerStack) == 0x2a0) ? 1 : -1];

// linker-alias: gCardEnabledUnreferencedStorage gCardEnabled 4 .bss
// linker-alias: gCardIpcArgumentBuffer gCardEnabled 0x20 .bss
// linker-alias: gCardCommonAndThreadStack gCardEnabled 0x80 .bss
__declspec(align(32)) CardCommonRuntimeStorage gCardEnabled;
extern CardIpcCommandArguments gCardIpcArgumentBuffer;
extern CardCommonState gCardCommonAndThreadStack;

extern void OS_SetThreadPriority(u32 *, u32);
extern void OS_WakeupThreadDirect(u32 *);
void CARDi_SetTask(u32 a) {
    u32 g = (u32)&gCardCommonAndThreadStack;
    OS_SetThreadPriority((u32 *)(g + 0x44), *(u32 *)(g + 0x108));
    *(u32 **)(g + 0x104) = (u32 *)(g + 0x44);
    *(u32 *)(g + 0x40) = a;
    *(u32 *)(g + 0x114) |= 8;
    OS_WakeupThreadDirect((u32 *)(g + 0x44));
}

extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern void OS_Terminate(void);
extern void OS_SleepThread(u32 *);
void CARDi_LockResource(s32 a, s32 b) {
    CardCommonState *g = (CardCommonState *)(u32)&gCardCommonAndThreadStack;
    u32 s = OS_DisableInterrupts();
    if (g->resourceLockId == a) {
        if (g->lockedResource != b) {
            OS_Terminate();
        }
    } else {
        goto cond;
    body:
        OS_SleepThread(g->resourceWaitQueue);
    cond:
        if (g->resourceLockId != -3) goto body;
        g->resourceLockId = a;
        g->lockedResource = b;
    }
    g->resourceLockCount++;
    g->ipcArguments->resultCode = 0;
    OS_RestoreInterrupts(s);
}

extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern void OS_Terminate(void);
extern void OS_WakeupThread(u32 *);
void CARDi_UnlockResource(s32 a, s32 b) {
    CardCommonState *g = (CardCommonState *)(u32)&gCardCommonAndThreadStack;
    s32 remainingLocks;
    u32 s = OS_DisableInterrupts();
    if (g->resourceLockId != a || g->resourceLockCount == 0) {
        OS_Terminate();
    } else {
        if (g->lockedResource != b) {
            OS_Terminate();
        }
        remainingLocks = g->resourceLockCount - 1;
        g->resourceLockCount = remainingLocks;
        if (remainingLocks == 0) {
            g->resourceLockId = -3;
            g->lockedResource = 0;
            OS_WakeupThread(g->resourceWaitQueue);
        }
    }
    g->ipcArguments->resultCode = 0;
    OS_RestoreInterrupts(s);
}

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
    CardCommonState *cardState = (CardCommonState *)(u32)&gCardCommonAndThreadStack;
    u32 romHeaderSourceAddress;
    cardState->resourceLockId = -3;
    cardState->resourceLockCount = 0;
    cardState->lockedResource = 0;
    cardState->ipcArguments = &gCardIpcArgumentBuffer;
    MIi_CpuClearFast(0, (u32 *)&gCardIpcArgumentBuffer, 0x60);
    DC_FlushRange((u32 *)&gCardIpcArgumentBuffer, 0x60);
    cardState->instructionCacheRangeThresholdBytes = -1;
    cardState->dataCacheRangeThresholdBytes = -1;
    if (!isNormal()) {
        romHeaderSourceAddress = 0x027ffe00;
        MI_CpuCopy8(romHeaderSourceAddress, romHeaderSourceAddress - 0x380, 0x160);
    }
    cardState->workerThreadPriority = 4;
    cardState->resourceWaitQueue[1] = 0;
    cardState->resourceWaitQueue[0] = 0;
    cardState->requestWaitQueue[1] = 0;
    cardState->requestWaitQueue[0] = 0;
    OS_CreateThread(cardState->workerThreadStorage, CARDi_TaskThread, 0, gCardRomBaseOffset, 0x400, cardState->workerThreadPriority);
    OS_WakeupThreadDirect(cardState->workerThreadStorage);
    PXI_SetFifoRecvCallback(0xb, CARDi_OnFifoRecv);
    if (!isNormal()) {
        CARD_Enable(1);
    }
}

u32 CARD_IsEnabled(void) {
    return gCardEnabled.enabled;
}

extern u32 CARD_IsEnabled(void);
extern void OS_Terminate(void);
void CARD_CheckEnabled(void) {
    if (CARD_IsEnabled() == 0) {
        OS_Terminate();
    }
}

void CARD_Enable(u32 enabled) {
    gCardEnabled.enabled = enabled;
}

extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern void OS_SleepThread(u32 *);
BOOL CARDi_WaitAsync(void) {
    CardCommonState *g = (CardCommonState *)(u32)&gCardCommonAndThreadStack;
    u32 s = OS_DisableInterrupts();
    goto cond;
body:
    OS_SleepThread(&g->requestWaitQueue[0]);
cond:
    if (g->statusFlags & 4) goto body;
    OS_RestoreInterrupts(s);
    return g->ipcArguments->resultCode == 0;
}

BOOL CARDi_TryWaitAsync(void) {
    return (gCardCommonAndThreadStack.statusFlags & 4) == 0;
}

u32 CARD_GetResultCode(void) {
    return gCardCommonAndThreadStack.ipcArguments->resultCode;
}

extern void CARDi_LockResource(s32, s32);
extern void OS_LockCard(u32);
void CARD_LockRom(u32 a) {
    CARDi_LockResource(a, 1);
    OS_LockCard(a);
}

extern void CARDi_UnlockResource(s32, s32);
extern void OS_UnlockCard(u32 a);
void CARD_UnlockRom(u32 a) {
    OS_UnlockCard(a);
    CARDi_UnlockResource(a, 1);
}

extern void CARDi_LockResource(s32, s32);
void CARD_LockBackup(u32 a) {
    CARDi_LockResource(a, 2);
}

extern BOOL CARD_TryWaitBackupAsync(void);
extern void CARD_WaitBackupAsync(void);
extern void CARDi_UnlockResource(s32, s32);
void CARD_UnlockBackup(u32 a) {
    if (CARD_TryWaitBackupAsync() == 0) {
        CARD_WaitBackupAsync();
    }
    CARDi_UnlockResource(a, 2);
}
