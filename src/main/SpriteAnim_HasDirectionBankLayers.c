#include "types.h"
u32 SpriteAnim_HasDirectionBankLayers(u8 *bankData, u32 requestedBank)
{
    u8 selectedBank = requestedBank & 1;
    u32 *bankView = (u32 *)(bankData + selectedBank * 16);
    u32 slotIndex = 0;
    for (;;) {
        if (slotIndex >= 4) return 0;
        if (bankView[4 + slotIndex] != 0xffffffff) return 1;
        slotIndex++;
    }
    return 0;
}
