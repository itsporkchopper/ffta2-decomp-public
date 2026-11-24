#include "types.h"

extern s32 Unit_BuildAbilityRows(s32 n, void *out, void *w, void *f);

s32 Unit_CountAbilityRows(void *unit, void *query)
{
    return Unit_BuildAbilityRows(0x20, 0, unit, query);
}
