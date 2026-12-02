#include "types.h"
extern s32 MenuWidget_GetEntryResultBonusSelector(void);
s32 UiWindow_ApplyEntryResultBonus(s32 baseValue, s32 bonusValueKind)
{
    float c;
    u32 n = 0;
    u32 fl = 0;
    s32 entryResultBonusSelector = MenuWidget_GetEntryResultBonusSelector();
    switch (bonusValueKind) {
    case 0:
        switch (entryResultBonusSelector) {
        case 0x39: c = 0.1f; break;
        case 0x3a: c = 0.2f; break;
        case 0x3b: c = 0.3f; break;
        default: return baseValue;
        }
        break;
    case 1:
        switch (entryResultBonusSelector) {
        case 0x33: n = 2; break;
        case 0x34: n = 4; break;
        case 0x35: n = 6; break;
        default: return baseValue;
        }
        fl = 1;
        break;
    case 2:
        switch (entryResultBonusSelector) {
        case 0x3c: c = 0.1f; break;
        case 0x3d: c = 0.2f; break;
        case 0x3e: c = 0.3f; break;
        default: return baseValue;
        }
        break;
    default:
        return baseValue;
    }
    if (fl == 0) {
        n = (u32)((float)baseValue * c);
        if (n == 0) n = 1;
    }
    return baseValue + n;
}
