#include "types.h"

extern u8 *BattleSlot_GetArray(void);
extern u32 BattleSlot_GetProperty(void *r, s32 id);
extern u32 Unit_GetProperty(void *w, s32 id);

static inline BOOL isz(void *unit)
{
    return Unit_GetProperty(unit, 6) == 0;
}

u8 *BattleSlot_FindByUnitSelector(s32 id)
{
    u8 *slotCursor = BattleSlot_GetArray();
    void *unit;
    s32 i;

    if (id < 0xc0 || id > 0xd1) {
        return slotCursor;
    }
    i = 0;
    goto cond;
body:
    unit = (void *)BattleSlot_GetProperty(slotCursor, 0x4a);
    if (!isz(unit)) {
        if (id == Unit_GetProperty(unit, 3)) {
            return slotCursor;
        }
    }
    i++;
    slotCursor += 0x48;
cond:
    if (i < 0x12) goto body;
    return 0;
}
