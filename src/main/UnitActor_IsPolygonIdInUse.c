#include "types.h"
extern void *UnitActor_GetUnit(void *p);
extern u32 Unit_GetProperty(void *p, s32 n);
typedef struct ActorPolygonAccess { struct ActorPolygonAccess *next; u8 p[0x60]; u32 polygonId; } ActorPolygonAccess;
typedef struct { u8 q[0x5a0]; ActorPolygonAccess *actors; u32 f5a4; u32 f5a8; u8 *extraInstances; } ManagerInstanceListAccess;
typedef struct { u8 p[0x2000]; ManagerInstanceListAccess s; } ActorManagerAccess;

#pragma opt_strength_reduction off
BOOL UnitActor_IsPolygonIdInUse(ActorManagerAccess *manager, u32 id)
{
    ActorPolygonAccess *actor = manager->s.actors;
    u8 *base;
    s32 i;
    goto c1;
b1:
    {
        BOOL b = (Unit_GetProperty(UnitActor_GetUnit(actor), 8) & 0x20) != 0;
        if (b == 0 && actor->polygonId == id) return 1;
        actor = actor->next;
    }
c1:
    if (actor != 0) goto b1;
    if (manager->s.extraInstances != 0) {
        base = manager->s.extraInstances + 0x48;
        i = 0;
        goto c2;
b2:
        {
            u32 polygonId = *(u32 *)(base + i * 0x54);
            if (polygonId != 0 && id == polygonId) return 1;
            i++;
        }
c2:
        if (i < 5) goto b2;
    }
    return 0;
}
