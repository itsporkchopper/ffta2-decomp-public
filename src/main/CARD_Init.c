#include "types.h"
typedef struct { u8 pad0[0x1c]; u32 sourceAddress; u32 destinationAddress; u32 remainingByteCount; s32 dmaChannel; u8 pad2c[0xc]; u32 completionCallbackAddress; u32 callbackArgument; u8 pad40[0x114 - 0x40]; u32 f114; } CardRomInitializationStatePrefixView;
extern CardRomInitializationStatePrefixView gCardCommonAndThreadStack;
extern struct { u32 romBaseOffset; u8 pad4[0x1c]; u32 romAccessor; } gCardRomBaseOffset;
extern void CARDi_InitCommon(void);
extern u32 CARDi_GetRomAccessor(void);
extern void CARD_InitPulledOutCallback(void);
void CARD_Init(void) {
    CardRomInitializationStatePrefixView *cardState = &gCardCommonAndThreadStack;
    if (cardState->f114 != 0) return;
    cardState->f114 = 1;
    cardState->remainingByteCount = 0;
    cardState->destinationAddress = 0;
    cardState->sourceAddress = 0;
    cardState->dmaChannel = -1;
    cardState->completionCallbackAddress = 0;
    cardState->callbackArgument = 0;
    gCardRomBaseOffset.romBaseOffset = 0;
    CARDi_InitCommon();
    gCardRomBaseOffset.romAccessor = CARDi_GetRomAccessor();
    CARD_InitPulledOutCallback();
}
