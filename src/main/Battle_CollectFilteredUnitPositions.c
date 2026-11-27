#include "types.h"
extern u32 *Battle_GetUnitTable(void);
extern u32 Unit_GetProperty(u32 o, u32 m);
extern s32 Unit_GetBattleSlotProperty(u32 o, s32 k);
static inline BOOL has(u32 o, u32 m) {
    return (Unit_GetProperty(o, 8) & m) != 0;
}
#pragma opt_lifetimes off
#pragma opt_propagation off
#pragma opt_strength_reduction off
#pragma opt_common_subs off
s32 Battle_CollectFilteredUnitPositions(u8 *out, u32 a, u8 x, u8 y, s32 flag) {
    s32 fl;
    s32 i;
    s32 n;
    u32 o;
    fl = flag;
    i = n = 0;
    goto cond;
body:
    o = Battle_GetUnitTable()[i];
    if (o == 0) goto next;
    if (!has(o, 8)) goto next;
    if (has(o, 0x20)) goto next;
    if (Unit_GetBattleSlotProperty(o, 0x2e) == 0xff) goto next;
    if (Unit_GetBattleSlotProperty(o, 0x2f) == 0xff) goto next;
    if (a == o && fl == 0) goto next;
    if (out != 0) {
        if (a == o) {
            out[n * 2] = x;
            out[n * 2 + 1] = y;
        } else {
            out[n * 2] = Unit_GetBattleSlotProperty(o, 0x2e);
            out[n * 2 + 1] = Unit_GetBattleSlotProperty(o, 0x2f);
        }
    }
    n++;
next:
    i++;
cond:
    if (i < 0x12) goto body;
    return n;
}
