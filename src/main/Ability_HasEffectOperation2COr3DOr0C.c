#include "types.h"
extern BOOL Ability_HasEffectOperation2C(s32 a);
extern BOOL Ability_HasEffectOperation3D(s32 a);
extern BOOL Ability_HasEffectOperation0C(s32 a);
BOOL Ability_HasEffectOperation2COr3DOr0C(s32 a) {
    if (Ability_HasEffectOperation2C(a) != 0) return 1;
    if (Ability_HasEffectOperation3D(a) != 0) return 1;
    if (Ability_HasEffectOperation0C(a) != 0) return 1;
    return 0;
}
