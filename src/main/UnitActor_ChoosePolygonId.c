#include "types.h"
extern BOOL UnitActor_IsPolygonIdInUse(void *a, s32 n);
s32 UnitActor_ChoosePolygonId(void *manager)
{
    s32 i = 5;
    goto cond;
body:
    if (UnitActor_IsPolygonIdInUse(manager, i) == 0) return i;
    i++;
cond:
    if (i <= 20) goto body;
    return 5;
}
