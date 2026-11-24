#include "types.h"

extern u32 Unit_GetProperty(void *w, s32 id);
extern u32 BattleSlot_GetProperty(void *r, s32 id);

u32 Unit_GetBattleSlotProperty(void *w, s32 id)
{
    u32 r = 0;

    if (w != 0) {
        r = Unit_GetProperty(w, 1);
    }
    return BattleSlot_GetProperty((void *)r, id);
}
