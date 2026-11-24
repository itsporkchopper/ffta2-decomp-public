#include "types.h"

typedef struct { u8 pad[0x2c]; u32 shutdownRequested; u32 f30; u32 detailRedrawRequested; u32 fullRefreshRequested; u32 ready; } G;
extern G gItemInfoState;
extern void Bg_ConfigureSubLayout(u32 a);
extern void ItemInfo_InitDetailPanel(void);
extern void MenuGraphics_ResetSubDisplay(void);

void ItemInfo_PrepareView(void)
{
    Bg_ConfigureSubLayout(4);
    gItemInfoState.shutdownRequested = 0;
    gItemInfoState.ready = 0;
    gItemInfoState.fullRefreshRequested = 1;
    gItemInfoState.detailRedrawRequested = 0;
    ItemInfo_InitDetailPanel();
    MenuGraphics_ResetSubDisplay();
}
