#include "types.h"

extern struct { u8 f0, f1; u8 pad_a[2]; u16 h4; u8 pad_b[2]; u32 f8; u32 fc; u32 f10; u32 f14; u32 f18; u32 f1c; u32 f20; u32 f24; u32 f28; u32 f2c; u32 f30; u32 f34; u32 f38; u8 pad_c[0x5a]; u16 cachedTextValue; u8 pad_d[4]; u32 f9c; } gItemInfoState;
extern struct { u32 f0, textObjectId; } gItemInfoRememberedDetailView;
extern u32 gItemInfoDetailTextHandles[10];
extern s32 Obj_PollGraphicsTransfer(u32 textObjectId);

s32 ItemInfo_AreTextTransfersComplete(void)
{
    s32 panelIndex;
    if (gItemInfoRememberedDetailView.textObjectId != -1) {
        if (Obj_PollGraphicsTransfer(gItemInfoRememberedDetailView.textObjectId) == 0) {
            return 0;
        }
    }
    if ((u32)gItemInfoState.cachedTextValue != -1) {
        if (Obj_PollGraphicsTransfer(gItemInfoState.cachedTextValue) == 0) {
            return 0;
        }
    }
    panelIndex = 0;
    goto cond;
body:
    if (gItemInfoDetailTextHandles[panelIndex] != -1) {
        if (Obj_PollGraphicsTransfer(gItemInfoDetailTextHandles[panelIndex]) == 0) {
            return 0;
        }
    }
    panelIndex++;
cond:
    if (panelIndex < 10) goto body;
    return 1;
}
