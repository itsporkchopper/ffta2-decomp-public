#pragma opt_lifetimes off
#include "types.h"
extern u32 BattleSlot_GetProperty(void *, u32);
extern s32 MenuWidget_GetEntryResultBonusSelector(void);
u16 UiWindow_CalculateEntryUnitGrowthBonus(s32 a, void *b)
{
    u32 base;
    u32 n;
    s32 x;
    s32 k;
    u32 v;
    if (b == 0) return 0;
    base = BattleSlot_GetProperty(b, 0x3b);
    if (a == 0) return base;
    n = 0;
    v = BattleSlot_GetProperty(b, 0x35);
    if (v != 0) {
        n = (a * 0x14) / 100;
        n = (n * v) / 100;
        if (n == 0) n = 1;
    }
    x = 0;
    k = 0;
    switch (MenuWidget_GetEntryResultBonusSelector()) {
    case 0x36: k = 1; break;
    case 0x37: k = 2; break;
    case 0x38: k = 3; break;
    }
    if (k != 0) {
        x = (a * k) / 10;
        if (x == 0) x = 1;
    }
    {
        s32 t = base + n;
        t = t + x;
        if (t > 0x3e7) t = 0x3e7;
        return t;
    }
}
