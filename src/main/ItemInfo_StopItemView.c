#include "types.h"

extern struct { u8 f0, f1; u8 pad_a[2]; u16 h4; u8 pad_b[2]; u32 f8; u32 fc; u32 f10; u32 f14; u32 f18; u32 f1c; u32 f20; u32 f24; u32 f28; u32 shutdownRequested; u32 f30; u32 f34; u32 f38; u32 f3c; } gItemInfoState;
extern void func_0210e940(void);
extern void func_0210e474(void);
extern void ItemInfo_ClearItemName(void);
extern void func_0210ddd4(void);

void ItemInfo_StopItemView(void)
{
    gItemInfoState.shutdownRequested = 1;
    func_0210e940();
    func_0210e474();
    ItemInfo_ClearItemName();
    func_0210ddd4();
}
