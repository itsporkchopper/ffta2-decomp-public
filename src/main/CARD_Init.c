#include "types.h"
typedef struct { u8 pad0[0x1c]; u32 f1c; u32 f20; u32 f24; s32 f28; u8 pad2c[0xc]; u32 f38; u32 f3c; u8 pad40[0x114 - 0x40]; u32 f114; } G;
extern G gCardCommonAndThreadStack;
extern struct { u32 f0; u8 pad4[0x1c]; u32 f20; } gCardRomBaseOffset;
extern void CARDi_InitCommon(void);
extern u32 CARDi_GetRomAccessor(void);
extern void CARD_InitPulledOutCallback(void);
void CARD_Init(void) {
    G *g = &gCardCommonAndThreadStack;
    if (g->f114 != 0) return;
    g->f114 = 1;
    g->f24 = 0;
    g->f20 = 0;
    g->f1c = 0;
    g->f28 = -1;
    g->f38 = 0;
    g->f3c = 0;
    gCardRomBaseOffset.f0 = 0;
    CARDi_InitCommon();
    gCardRomBaseOffset.f20 = CARDi_GetRomAccessor();
    CARD_InitPulledOutCallback();
}
