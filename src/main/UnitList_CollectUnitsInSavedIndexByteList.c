#include "types.h"
extern u8 *SaveData_GetSecondaryBlockThunk(void);
extern u8 *BattleSlot_GetArray(void);
extern u32 BattleSlot_GetProperty(u8 *o, u32 k);
extern u32 Unit_GetProperty(u32 o, u32 m);
static inline BOOL z(u32 o) {
    return Unit_GetProperty(o, 6) == 0;
}
static inline BOOL has(u32 o, u32 m) {
    return (Unit_GetProperty(o, 8) & m) != 0;
}
#pragma opt_strength_reduction off
s32 UnitList_CollectUnitsInSavedIndexByteList(u32 *out, s32 max) {
    u8 *p;
    u32 o;
    s32 n;
    s32 i;
    u8 *tab;
    s32 k;
    s32 found;
    u32 t;
    tab = SaveData_GetSecondaryBlockThunk() + 0x5d0 + 0x1000;
    p = BattleSlot_GetArray();
    n = 0;
    i = 0;
    goto cond;
body:
    o = BattleSlot_GetProperty(p, 0x4a);
    if (z(o)) goto next;
    if (has(o, 0x20)) goto next;
    if (!has(o, 0x100)) goto next;
    t = Unit_GetProperty(o, 2) & 0xff;
    found = 0;
    k = 0;
    goto kc;
kb:
    if (tab[k] != 0) {
        if (t == tab[k] - 1) {
            found = 1;
            goto kd;
        }
    }
    k++;
kc:
    if (k < 8) goto kb;
kd:
    if (found == 0) goto next;
    if (out != 0) out[n] = o;
    n++;
    if (n > max) {
        n = max;
        goto end;
    }
next:
    i++;
    p += 0x48;
cond:
    if (i < 0x12) goto body;
end:
    return n;
}
