#include "types.h"

extern u16 *ItemData_GetRecord(void);

s32 BattleVisual_ShouldOverrideItemEffectSound(void) {
    switch (*ItemData_GetRecord()) {
    case 0xf: case 0x10: case 0x11: case 0x13: case 0x18:
        return 1;
    default:
        return 0;
    }
}
