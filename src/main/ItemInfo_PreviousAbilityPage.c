#include "types.h"

extern struct { u8 pageIndex, pageCount; u8 pad_a[2]; u16 h4; u8 pad_b[2]; u32 f8; u32 padc; u32 f10; u32 f14; u32 f18; u32 f1c; u32 f20; u32 f24; u32 pad28; u32 f2c; u32 textRedrawRequested; u32 f34; u32 f38; } gItemInfoState;
extern struct { u32 detailView; u32 pad; u32 transitionState; } gItemInfoDetailPanel;
extern void Sound_PlayMenuEffect(s32 effectId);

void ItemInfo_PreviousAbilityPage(void)
{
    if (gItemInfoDetailPanel.detailView == 4 && gItemInfoDetailPanel.transitionState == 2) {
        if (gItemInfoState.pageCount > 1) {
            if (gItemInfoState.pageIndex == 0) {
                gItemInfoState.pageIndex = gItemInfoState.pageCount - 1;
            } else {
                gItemInfoState.pageIndex = gItemInfoState.pageIndex - 1;
            }
            gItemInfoState.textRedrawRequested = 1;
            Sound_PlayMenuEffect(8);
        }
    }
}
