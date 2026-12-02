#include "types.h"
extern BOOL UnitActor_IsPolygonIdInUse(void *manager, s32 n);
s32 UnitActor_ChoosePolygonId(void *actorManager)
{
    s32 i = 5;
    goto cond;
body:
    if (UnitActor_IsPolygonIdInUse(actorManager, i) == 0) return i;
    i++;
cond:
    if (i <= 20) goto body;
    return 5;
}
