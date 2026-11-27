#pragma opt_lifetimes off
#include "types.h"
extern u32 Unit_GetProperty(u32, u32);
extern u32 BattleSlot_GetProperty();
extern u32 Unit_ResolveSelector();
extern void SaveData_SetRecordedUnitAssociation();
static inline BOOL z6(u32 a) { return Unit_GetProperty(a, 6) == 0; }
static inline BOOL m8(u32 a, u32 m) { return (Unit_GetProperty(a, 8) & m) != 0; }
void Unit_RecordSavedSelectorAssociationFromBattleSlot(u32 a, u32 b)
{
    u32 h;
    u32 n;
    u32 t;
    s32 y;
    s32 x;
    h = BattleSlot_GetProperty(a, 0x4a);
    if (z6(h)) return;
    if (m8(h, 0x20)) return;
    n = 0;
    if (m8(h, 0x20)) {
        if (m8(h, 0x1000)) n = 1;
    }
    if (n) return;
    n = (u8)Unit_GetProperty(h, 3);
    if (n < 0xc0) return;
    h = Unit_ResolveSelector((u8)(b + 0x7f));
    t = (u8)Unit_GetProperty(h, 3);
    if (t >= 0xc0) b = (u8)(t - 0xbf);
    else b = 0x1f;
    y = 0;
    x = 0;
    if (!m8(h, 1)) {
        if (!m8(h, 4)) x = 1;
    }
    if (x) {
        if (!m8(h, 0x20)) y = 1;
    }
    if (y) b = (u8)(b | 0x20);
    if (m8(h, 1)) b = (u8)(b | 0x40);
    if (m8(h, 4)) b = (u8)(b | 0x80);
    SaveData_SetRecordedUnitAssociation((u8)(n - 0xc0), b);
}
