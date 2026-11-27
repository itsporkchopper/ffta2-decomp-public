#include "types.h"

extern u8 *AbilityGroup_GetData(s32);

s32 PartyMenu_CompareAbilityGroupChoices(s32 *a, s32 *b) {
    u8 *x = AbilityGroup_GetData(*a);
    u8 *y = AbilityGroup_GetData(*b);
    s32 d = x[10] - y[10];
    if (d == 0) {
        d = *a - *b;
    }
    return d;
}
