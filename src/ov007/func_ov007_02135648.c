#include "types.h"

extern u8 *gClanPubWindow;
extern void func_ov007_02134408(u8 *p, u32 v);

void func_ov007_02135648(void)
{
    if (gClanPubWindow == 0) {
        return;
    }
    func_ov007_02134408(gClanPubWindow, 0);
    *(u32 *)(gClanPubWindow + 0xa8) |= 0x100;
}
