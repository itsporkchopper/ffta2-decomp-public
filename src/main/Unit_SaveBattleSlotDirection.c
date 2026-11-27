#include "types.h"
extern u32 Unit_GetProperty(u32, u32);
extern u32 BattleSlot_GetProperty();
extern void Unit_SetSavedBattleSlotDirection();
static inline BOOL z6(u32 a) { return Unit_GetProperty(a, 6) == 0; }
static inline BOOL m8(u32 a, u32 m) { return (Unit_GetProperty(a, 8) & m) != 0; }
void Unit_SaveBattleSlotDirection(u32 a)
{
    u32 h;
    u32 n;
    s32 fl;
    h = BattleSlot_GetProperty(a, 0x4a);
    if (z6(h)) return;
    if (m8(h, 0x20)) return;
    fl = 0;
    if (m8(h, 0x20)) {
        if (m8(h, 0x1000)) fl = 1;
    }
    if (fl) return;
    n = Unit_GetProperty(h, 2) & 0xff;
    if (n == 0) return;
    Unit_SetSavedBattleSlotDirection((u8)(n - 1), (u8)BattleSlot_GetProperty(a, 0x30));
}
