#include "types.h"

extern struct { u8 f0, f1; u8 pad_a[2]; u16 itemId; u8 pad_b[2]; u32 f8; u32 fc; u32 f10; u32 f14; u32 f18; u32 f1c; u32 f20; u32 f24; u32 f28; u32 f2c; u32 f30; u32 f34; u32 f38; u32 f3c; } gItemInfoState;
extern void MenuTransition_Start(s32 transitionMode, s32 taskContextAddress);

void ItemInfo_BeginItemViewTransition(u16 itemId)
{
    MenuTransition_Start(2, 0);
    gItemInfoState.itemId = itemId;
}
