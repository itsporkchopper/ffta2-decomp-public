#include "types.h"
#include "unit_actor.h"
extern void UnitActor_SetTextureUploadOnReuseSuppressed(u32 *, u32);
void UnitActorManager_ClearTextureUploadOnReuseSuppression(UnitActorManager *p)
{
    UnitActor *n = p->activeActorHead;
    goto cond;
body:
    UnitActor_SetTextureUploadOnReuseSuppressed((u32 *)n, 0);
    n = n->next;
cond:
    if (n != 0) goto body;
}
