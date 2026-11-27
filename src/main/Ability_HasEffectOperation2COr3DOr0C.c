#include "types.h"
extern BOOL func_020457a8(s32 a);
extern BOOL func_020457f4(s32 a);
extern BOOL func_02045840(s32 a);
BOOL Ability_HasEffectOperation2COr3DOr0C(s32 a) {
    if (func_020457a8(a) != 0) return 1;
    if (func_020457f4(a) != 0) return 1;
    if (func_02045840(a) != 0) return 1;
    return 0;
}
