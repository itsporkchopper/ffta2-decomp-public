#include "types.h"
extern BOOL func_02048bb4(s32 a);
extern BOOL Unit_TestFlag(s32 a, s32 b);
BOOL Battle_ShouldDuplicateWeaponActionCommands(s32 a, s32 b, s32 c) {
    if (func_02048bb4(c) == 0) return 0;
    if (b == 0x31f) {
        if (Unit_TestFlag(a, 0x32) != 0) return 1;
    }
    return 0;
}
