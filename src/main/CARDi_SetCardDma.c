#pragma opt_propagation off
#include "types.h"
typedef struct { u8 pad[0x1c]; u32 f1c; u32 f20; u32 f24; u32 f28; } G;
typedef struct { u32 f0; u32 f4; } H;
extern G gCardCommonAndThreadStack;
extern H gCardRomState;
extern void MIi_CardDmaCopy32(u32, u32, u32, u32);
extern void CARDi_SetRomOp(u32, u32);
void CARDi_SetCardDma(void) {
    G *g = (G *)(u32)&gCardCommonAndThreadStack;
    H *h = (H *)(u32)&gCardRomState;
    MIi_CardDmaCopy32(g->f28, 0x04100010, g->f20, 0x200);
    CARDi_SetRomOp((g->f1c >> 8) | 0xb7000000, g->f1c << 24);
    *(vu32 *)0x040001a4 = h->f4;
}
