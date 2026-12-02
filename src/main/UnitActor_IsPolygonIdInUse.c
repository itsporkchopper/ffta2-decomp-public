#include "types.h"
#include "unit_actor.h"
extern void *UnitActor_GetUnit(void *p);
extern u32 Unit_GetProperty(void *unit, s32 n);

#pragma opt_strength_reduction off
BOOL UnitActor_IsPolygonIdInUse(UnitActorManager *actorManager, u32 requestedPolygonId)
{
    UnitActor *actor = actorManager->activeActorHead;
    u8 *projectionPolygonIdBase;
    s32 i;
    goto c1;
b1:
    {
        BOOL b = (Unit_GetProperty(UnitActor_GetUnit(actor), 8) & 0x20) != 0;
        if (b == 0 && actor->polygonId == requestedPolygonId) return 1;
        actor = actor->next;
    }
c1:
    if (actor != 0) goto b1;
    if (actorManager->projectionInstances != 0) {
        projectionPolygonIdBase = (u8 *)&((SpriteInstance *)actorManager->projectionInstances)->polygonId;
        i = 0;
        goto c2;
b2:
        {
            u32 projectionPolygonId = *(u32 *)(projectionPolygonIdBase + i * SPRITE_INSTANCE_SIZE);
            if (projectionPolygonId != 0 && requestedPolygonId == projectionPolygonId) return 1;
            i++;
        }
c2:
        if (i < 5) goto b2;
    }
    return 0;
}
