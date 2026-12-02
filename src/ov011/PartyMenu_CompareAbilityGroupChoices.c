#include "ability_data.h"


s32 PartyMenu_CompareAbilityGroupChoices(s32 *a, s32 *b) {
    AbilityGroupData *x = AbilityGroup_GetData(*a);
    AbilityGroupData *y = AbilityGroup_GetData(*b);
    s32 d = x->sortOrder - y->sortOrder;
    if (d == 0) {
        d = *a - *b;
    }
    return d;
}
