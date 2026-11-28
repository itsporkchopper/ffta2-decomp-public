#include "types.h"

extern struct { u8 f0, f1; u8 pad_a[2]; u16 h4; u8 pad_b[2]; u32 viewKind; u32 padc; u32 f10; u32 f14; u32 f18; u32 f1c; u32 f20; u32 f24; u32 pad28; u32 f2c; u32 f30; u32 f34; u32 f38; } gItemInfoState;
extern s32 ItemInfo_RequestUnitTransition(s32 unit, s32 showItemView);

s32 ItemInfo_RequestUnitTransitionForCurrentView(s32 unit)
{
    s32 viewKind = gItemInfoState.viewKind;
    if (viewKind == 2) {
        return ItemInfo_RequestUnitTransition(unit, 1);
    }
    if (viewKind != 1) {
        return 0;
    }
    return ItemInfo_RequestUnitTransition(unit, 0);
}
