#include "types.h"
extern BOOL ItemData_IsTypeFifteenToSeventeenNineteenTwentyOrTwentyFour(s32 a);
extern BOOL Unit_TestFlag(s32 a, s32 b);
BOOL Battle_ShouldDuplicateWeaponActionCommands(s32 a, s32 b, s32 c) {
    if (ItemData_IsTypeFifteenToSeventeenNineteenTwentyOrTwentyFour(c) == 0) return 0;
    if (b == 0x31f) {
        if (Unit_TestFlag(a, 0x32) != 0) return 1;
    }
    return 0;
}
