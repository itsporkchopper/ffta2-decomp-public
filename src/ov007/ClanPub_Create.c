#include "types.h"

extern u8 *gClanPubWindow;
extern void ClanPub_HandleMessage(void);
extern void UiObj_Create(u32 a, u32 b, void *fn, void *args);

void ClanPub_Create(u32 a, u32 b)
{
    u32 args[3];
    if (gClanPubWindow != 0) {
        return;
    }
    args[1] = a;
    args[2] = b;
    UiObj_Create(0, 0x2e0, ClanPub_HandleMessage, args);
}
