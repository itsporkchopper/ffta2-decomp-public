#include "types.h"
extern u32 Unit_GetProperty(u8 *o, u32 m);
extern u32 Unit_TestFlagSafe(u8 *o, u32 k);
extern u32 BattleSlot_GetProperty(u8 *o, u32 k);
static inline BOOL z(u8 *o) {
    return Unit_GetProperty(o, 6) == 0;
}
static inline BOOL has(u8 *o, u32 m) {
    return (Unit_GetProperty(o, 8) & m) != 0;
}
void Unit_IncrementTurnStartCount(u8 *o) {
    u8 *p;
    u32 v;
    if (z(o)) return;
    if (has(o, 0x40)) return;
    if (Unit_TestFlagSafe(o, 1) != 0) return;
    p = (u8 *)Unit_GetProperty(o, 1);
    if (p == 0) return;
    v = BattleSlot_GetProperty(p, 0x31) + 1;
    if (v > 0xff) v = 0xff;
    p[0xb] = v;
}
