#include "types.h"

extern u8 *BattleSlot_GetArray(void);
extern void *BattleSlot_GetProperty(void *p, u32 n);

u8 *BattleSlot_FindFreeRecord(u8 *slotIndexOut)
{
    u8 *slotCursor;
    u32 i;

    slotCursor = BattleSlot_GetArray();
    i = 0;
    goto cond;
body:
    if (BattleSlot_GetProperty(slotCursor, 0x4a) == 0) {
        if (slotIndexOut != 0) *slotIndexOut = i;
        return slotCursor;
    }
    i++;
    slotCursor += 0x48;
cond:
    if ((s32)i < 0x12) goto body;
    return 0;
}
