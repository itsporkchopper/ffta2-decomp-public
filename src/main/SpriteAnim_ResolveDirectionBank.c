#include "types.h"

u32 SpriteAnim_ResolveDirectionBank(u8 *bankData, u32 requestedBank)
{
    u32 *bankView;
    u32 selectedBank;
    u32 slotIndex = 0;
    selectedBank = requestedBank & 1;
    bankView = (u32 *)(bankData + selectedBank * 16);
    for (;;) {
        if (slotIndex >= 4) {
            selectedBank = 0;
            break;
        }
        if (bankView[4 + slotIndex] != 0xffffffff) break;
        slotIndex++;
    }
    return selectedBank;
}
