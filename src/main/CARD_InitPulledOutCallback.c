#include "types.h"
extern void PXI_Init(void);
extern void PXI_SetFifoRecvCallback(u32, void *);
extern void CARDi_PulledOutCallback(void);
extern struct { u32 f0; u32 f4; } gCardPulledOutState;
void CARD_InitPulledOutCallback(void) {
    PXI_Init();
    PXI_SetFifoRecvCallback(0xe, (void *)CARDi_PulledOutCallback);
    gCardPulledOutState.f4 = 0;
}
