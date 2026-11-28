#include "types.h"
typedef struct { u8 pad0[4]; u32 romControlWord; } CardRomDmaStatePrefixView;
typedef struct { u8 pad0[0x1c]; u32 sourceAddress; u32 destinationAddress; u32 remainingByteCount; u32 dmaChannel; u8 pad2c[0x118 - 0x2c]; u32 instructionCacheRangeThresholdBytes; u32 dataCacheRangeThresholdBytes; } CardRomDmaCommonStateView;
typedef struct { u8 pad0[0x60]; u32 romControlTemplate; } CardRomHeaderControlPrefixView;
extern CardRomDmaCommonStateView gCardCommonAndThreadStack;
extern CardRomHeaderControlPrefixView *gCardRomHeaderAddress;
extern u32 OS_GetDTCMAddress(void);
extern u32 Interrupt_DispatchPendingHandler;
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern void IC_InvalidateRange(u32, u32);
extern void IC_InvalidateAll(void);
extern void DC_StoreRange(u32, u32);
extern void DC_InvalidateRange(u32, u32);
extern void DC_WaitWriteBufferEmpty(void);
extern void DC_FlushAll(void);
extern void OS_SetIrqFunction(u32, void *);
extern void OS_ResetRequestIrqMask(u32);
extern void OS_EnableIrqMask(u32);
extern void CARDi_OnReadCard(void);
extern void CARDi_SetCardDma(void);
static inline BOOL istcm(u32 bufferAddress, u32 byteCount)
{
    u32 dtcmAddress = OS_GetDTCMAddress();
    return ((bufferAddress + byteCount > (u32)&Interrupt_DispatchPendingHandler) && (bufferAddress < 0x2000000)) ||
           ((dtcmAddress < bufferAddress + byteCount) && (dtcmAddress + 0x4000 > bufferAddress));
}
BOOL CARDi_TryReadCardDma(CardRomDmaStatePrefixView *romState) {
    CardRomDmaCommonStateView *cardState = &gCardCommonAndThreadStack;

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
        if (cardState->dmaChannel <= 3) r1 = 1;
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
