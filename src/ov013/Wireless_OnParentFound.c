#include "types.h"

extern void Wireless_AddFoundParent(void);
extern u8 gWirelessScanCallbackStack[];
extern void func_0201de00(void *f, void *d, s32 sz, void *a, s32 b, s32 c, s32 d2);

void Wireless_OnParentFound(void *a)
{
    func_0201de00(Wireless_AddFoundParent, gWirelessScanCallbackStack, 0x4000, a, 0, 0, 0);
}
