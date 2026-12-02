#include "types.h"

enum { CARD_ROM_SECTOR_BYTES = 0x200 };

typedef struct CardRomState CardRomState;
typedef void (*CardRomReadAccessor)(CardRomState *);

struct CardRomState {
    CardRomReadAccessor readAccessor;
    u32 romControlWord;
    u32 cachedSectorOffset;
    u32 reserved[5];
    u8 cachedSector[CARD_ROM_SECTOR_BYTES];
};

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

/* CARD_Init addresses the aligned ROM state from the preceding ROM base word. */
typedef struct {
    u32 romBaseOffset;
    u8 alignmentPadding[0x1c];
    CardRomState romState;
} CardRomBaseOffsetView;

extern CardRomState gCardRomState;
extern CardCommonState gCardCommonAndThreadStack;
extern CardRomBaseOffsetView gCardRomBaseOffset;
extern void MI_CpuCopy8(u32, u32, u32);
extern void MIi_CardDmaCopy32(u32, u32, u32, u32);
extern void CARDi_SetRomOp(u32, u32);
extern void MI_StopDma(u32);
extern void OS_DisableIrqMask(u32);
extern void OS_ResetRequestIrqMask(u32);
extern u32 CARDi_ReadRomIDCore(void);
extern void CARDi_CheckPulledOutCore(u32 a);
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern void OS_WakeupThread(void *);
extern void OS_WakeupThreadDirect(void *);
extern void CARDi_SetCardDma(void);
extern u32 OS_GetDTCMAddress(void);
extern u32 Interrupt_DispatchPendingHandler;
extern void IC_InvalidateRange(u32, u32);
extern void IC_InvalidateAll(void);
extern void DC_StoreRange(u32, u32);
extern void DC_InvalidateRange(u32, u32);
extern void DC_WaitWriteBufferEmpty(void);
extern void DC_FlushAll(void);
extern void OS_SetIrqFunction(u32, void *);
extern void OS_EnableIrqMask(u32);
extern void CARDi_OnReadCard(void);
extern BOOL CARDi_ReadFromCache(CardRomState *);
extern u32 gOsThreadInfo[];
extern void CARD_CheckEnabled(void);
extern void OS_SleepThread(void *);
extern BOOL CARDi_TryReadCardDma(CardRomState *);
extern void CARD_WaitRomAsync(void);
extern void CARDi_SetTask(void *);
extern void CARDi_ReadRomSyncCore(void *);
extern void CARDi_InitCommon(void);
extern CardRomReadAccessor CARDi_GetRomAccessor(void);
extern void CARD_InitPulledOutCallback(void);
extern void CARDi_WaitAsync(void);
extern void CARDi_ReadCard(CardRomState *);

BOOL CARDi_ReadFromCache(CardRomState *romState) {
    CardCommonState *g = (CardCommonState *)(u32)&gCardCommonAndThreadStack;
    u32 a = ((volatile CardCommonState *)g)->sourceAddress & -0x200;
    if (a == romState->cachedSectorOffset) {
        u32 off = g->sourceAddress - a;
        u32 n = 0x200 - off;
        if (n > g->remainingByteCount) n = g->remainingByteCount;
        MI_CpuCopy8((u32)(romState->cachedSector + off), g->destinationAddress, n);
        g->sourceAddress += n;
        g->destinationAddress += n;
        g->remainingByteCount -= n;
    }
    return g->remainingByteCount != 0;
}

void CARDi_SetRomOp(u32 commandHighWord, u32 commandLowWord) {
    vu8 *cardRegisterBytes;
    while (*(vu32 *)0x040001a4 & 0x80000000) {}
    cardRegisterBytes = (vu8 *)0x040001a1;
    cardRegisterBytes[0] = 0xc0;
    cardRegisterBytes[7] = commandHighWord >> 24;
    cardRegisterBytes[8] = commandHighWord >> 16;
    cardRegisterBytes[9] = commandHighWord >> 8;
    cardRegisterBytes[10] = commandHighWord;
    cardRegisterBytes[11] = commandLowWord >> 24;
    cardRegisterBytes[12] = commandLowWord >> 16;
    cardRegisterBytes[13] = commandLowWord >> 8;
    cardRegisterBytes[14] = commandLowWord;
}

#pragma push
#pragma opt_propagation off
void CARDi_SetCardDma(void) {
    CardCommonState *g = (CardCommonState *)(u32)&gCardCommonAndThreadStack;
    CardRomState *romState = (CardRomState *)(u32)&gCardRomState;
    MIi_CardDmaCopy32(g->dmaChannel, 0x04100010, g->destinationAddress, 0x200);
    CARDi_SetRomOp((g->sourceAddress >> 8) | 0xb7000000, g->sourceAddress << 24);
    *(vu32 *)0x040001a4 = romState->romControlWord;
}

#pragma pop

void CARDi_OnReadCard(void) {
    void *cardState;
    void (*completionCallback)(u32);
    u32 callbackArgument;
    u32 interruptState;
    u32 hasRemainingBytes;
    MI_StopDma(gCardCommonAndThreadStack.dmaChannel);
    cardState = &gCardCommonAndThreadStack;
    ((CardCommonState *)cardState)->sourceAddress += 0x200;
    ((CardCommonState *)cardState)->destinationAddress += 0x200;
    hasRemainingBytes = ((((CardCommonState *)cardState)->remainingByteCount -= 0x200) != 0) ? 1 : 0;
    if (hasRemainingBytes == 0) {
        OS_DisableIrqMask(0x80000);
        OS_ResetRequestIrqMask(0x80000);
        cardState = &gCardCommonAndThreadStack;
        CARDi_CheckPulledOutCore(CARDi_ReadRomIDCore());
        ((CardCommonState *)cardState)->ipcArguments->resultCode = 0;
        completionCallback = (void (*)(u32))((CardCommonState *)cardState)->completionCallbackAddress;
        callbackArgument = ((CardCommonState *)cardState)->callbackArgument;
        interruptState = OS_DisableInterrupts();
        ((CardCommonState *)cardState)->statusFlags &= ~0x4c;
        OS_WakeupThread(&((CardCommonState *)cardState)->requestWaitQueue[0]);
        if (((CardCommonState *)cardState)->statusFlags & 0x10) {
            OS_WakeupThreadDirect(&((CardCommonState *)cardState)->workerThreadStorage[0]);
        }
        OS_RestoreInterrupts(interruptState);
        if (completionCallback != 0) {
            completionCallback(callbackArgument);
        }
    } else {
        CARDi_SetCardDma();
    }
}

typedef struct {
    u8 padding00[0x60];
    u32 romControlTemplate;
} CardRomHeaderControlPrefixView;

#define CARD_ROM_FIELD_OFFSET(type, field) ((u32)&((type *)0)->field)
typedef char CardRomStateSize[(sizeof(CardRomState) == 0x220) ? 1 : -1];
typedef char CardRomSectorOffset[(CARD_ROM_FIELD_OFFSET(CardRomState, cachedSector) == 0x20) ? 1 : -1];

__declspec(align(32)) CardRomState gCardRomState;

CardRomHeaderControlPrefixView *gCardRomHeaderAddress = (CardRomHeaderControlPrefixView *)0x027ffe00;

static inline BOOL istcm(u32 bufferAddress, u32 byteCount)
{
    u32 dtcmAddress = OS_GetDTCMAddress();
    return ((bufferAddress + byteCount > (u32)&Interrupt_DispatchPendingHandler) && (bufferAddress < 0x2000000)) ||
           ((dtcmAddress < bufferAddress + byteCount) && (dtcmAddress + 0x4000 > bufferAddress));
}
BOOL CARDi_TryReadCardDma(CardRomState *romState) {
    CardCommonState *cardState = &gCardCommonAndThreadStack;

    u32 r1;
    u32 transferByteCount;
    u32 dmaEligible;
    u32 r7;
    u32 r8;
    u32 destinationAddress;
    u32 destinationCacheLineOffset;

    r1 = r8 = r7 = dmaEligible = 0;
    destinationAddress = cardState->destinationAddress;
    destinationCacheLineOffset = destinationAddress & 0x1f;
    transferByteCount = cardState->remainingByteCount;
    if (destinationCacheLineOffset == 0) {
        if ((u32)cardState->dmaChannel <= 3) r1 = 1;
    }
    if (r1 != 0) {
        if (!istcm(destinationAddress, transferByteCount)) r8 = 1;
    }
    if (r8 != 0) {
        if (((cardState->sourceAddress | transferByteCount) & 0x1ff) == 0) r7 = 1;
    }
    if (r7 != 0 && transferByteCount != 0) dmaEligible = 1;
    romState->romControlWord = (gCardRomHeaderAddress->romControlTemplate & ~0x7000000) | 0xa1000000;
    if (dmaEligible != 0) {
        u32 interruptState = OS_DisableInterrupts();
        if (transferByteCount < cardState->instructionCacheRangeThresholdBytes) {
            IC_InvalidateRange(destinationAddress, transferByteCount);
        } else {
            IC_InvalidateAll();
        }
        if (transferByteCount < cardState->dataCacheRangeThresholdBytes) {
            if (destinationCacheLineOffset != 0) {
                destinationAddress -= destinationCacheLineOffset;
                DC_StoreRange(destinationAddress, 0x20);
                DC_StoreRange(destinationAddress + transferByteCount, 0x20);
                transferByteCount += 0x20;
            }
            DC_InvalidateRange(destinationAddress, transferByteCount);
            DC_WaitWriteBufferEmpty();
        } else {
            DC_FlushAll();
        }
        OS_SetIrqFunction(0x80000, (void *)CARDi_OnReadCard);
        OS_ResetRequestIrqMask(0x80000);
        OS_EnableIrqMask(0x80000);
        OS_RestoreInterrupts(interruptState);
        CARDi_SetCardDma();
    }
    return dmaEligible;
}

void CARDi_ReadCard(CardRomState *romState) {
    CardCommonState *cardState = &gCardCommonAndThreadStack;
    u32 *sectorBuffer;
    u32 sourceAddress, sectorOffset;
    u32 cardStatus, wordIndex, sectorBytesRead;
    for (;;) {
        sourceAddress = cardState->sourceAddress;
        sectorOffset = sourceAddress & -0x200;
        if (sectorOffset != sourceAddress || ((sectorBuffer = (u32 *)cardState->destinationAddress, (u32)sectorBuffer & 3) != 0) || cardState->remainingByteCount < 0x200) {
            romState->cachedSectorOffset = sectorOffset;
            sectorBuffer = (u32 *)romState->cachedSector;
        }
        CARDi_SetRomOp((sectorOffset >> 8) | 0xb7000000, sectorOffset << 24);
        wordIndex = 0;
        sectorBytesRead = 0;
        *(vu32 *)0x40001a4 = romState->romControlWord;
        do {
            cardStatus = *(vu32 *)0x40001a4;
            if (cardStatus & 0x800000) {
                u32 d = *(vu32 *)0x4100010;
                if (sectorBytesRead < 0x200) {
                    sectorBuffer[wordIndex] = d;
                    sectorBytesRead += 4;
                    wordIndex++;
                }
            }
        } while (cardStatus & 0x80000000);
        if (sectorBuffer == (u32 *)cardState->destinationAddress) {
            gCardCommonAndThreadStack.sourceAddress += 0x200;
            gCardCommonAndThreadStack.destinationAddress += 0x200;
            if ((gCardCommonAndThreadStack.remainingByteCount -= 0x200) != 0) continue;
        } else {
            if (CARDi_ReadFromCache(romState) != 0) continue;
        }
        return;
    }
}

u32 CARDi_ReadRomIDCore(void) {
    u32 romControlWord;
    vu32 *romControlRegister = (vu32 *)0x40001a4;
    CARDi_SetRomOp(0xb8000000, 0);
    romControlWord = (gCardRomHeaderAddress->romControlTemplate & ~0x7000000) | 0xa7000000;
    *romControlRegister = romControlWord & -0x2000;
    while ((*romControlRegister & 0x800000) == 0) {
    }
    return *(vu32 *)0x4100010;
}

void CARDi_ReadRomSyncCore(void *unusedCommonState) {
    CardRomState *romState;
    void *p;
    void (*callback)(u32);
    u32 callbackArg;
    u32 irq;
    romState = &gCardRomState;
    if (CARDi_ReadFromCache(romState) != 0) {
        romState->readAccessor(romState);
    }
    p = &gCardCommonAndThreadStack;
    CARDi_CheckPulledOutCore(CARDi_ReadRomIDCore());
    ((CardCommonState *)p)->ipcArguments->resultCode = 0;
    callback = (void (*)(u32))((CardCommonState *)p)->completionCallbackAddress;
    callbackArg = ((CardCommonState *)p)->callbackArgument;
    irq = OS_DisableInterrupts();
    ((CardCommonState *)p)->statusFlags &= ~0x4c;
    OS_WakeupThread(&((CardCommonState *)p)->requestWaitQueue[0]);
    if (((CardCommonState *)p)->statusFlags & 0x10) {
        OS_WakeupThreadDirect(&((CardCommonState *)p)->workerThreadStorage[0]);
    }
    OS_RestoreInterrupts(irq);
    if (callback != 0) {
        callback(callbackArg);
    }
}

void CARDi_ReadRom(u32 dmaChannel, u32 romOffset, u32 destinationAddress, u32 byteCount, u32 completionCallbackAddress, u32 callbackArgument, u32 asynchronous) {
    CardRomState *romState = &gCardRomState;
    CardCommonState *cardState = &gCardCommonAndThreadStack;
    u32 interruptState;
    CARD_CheckEnabled();
    interruptState = OS_DisableInterrupts();
    goto cond;
body:
    OS_SleepThread(cardState->requestWaitQueue);
cond:
    if ((((volatile CardCommonState *)cardState)->statusFlags & 4) != 0) goto body;
    cardState->statusFlags |= 4;
    cardState->completionCallbackAddress = completionCallbackAddress;
    cardState->callbackArgument = callbackArgument;
    OS_RestoreInterrupts(interruptState);
    cardState->dmaChannel = dmaChannel;
    cardState->destinationAddress = destinationAddress;
    cardState->sourceAddress = romOffset + gCardRomBaseOffset.romBaseOffset;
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

void CARD_Init(void) {
    CardCommonState *cardState = &gCardCommonAndThreadStack;
    if (cardState->statusFlags != 0) return;
    cardState->statusFlags = 1;
    cardState->remainingByteCount = 0;
    cardState->destinationAddress = 0;
    cardState->sourceAddress = 0;
    cardState->dmaChannel = -1;
    cardState->completionCallbackAddress = 0;
    cardState->callbackArgument = 0;
    gCardRomBaseOffset.romBaseOffset = 0;
    CARDi_InitCommon();
    gCardRomBaseOffset.romState.readAccessor = CARDi_GetRomAccessor();
    CARD_InitPulledOutCallback();
}

void CARD_WaitRomAsync(void) {
    CARDi_WaitAsync();
}

CardRomReadAccessor CARDi_GetRomAccessor(void) {
    return CARDi_ReadCard;
}
