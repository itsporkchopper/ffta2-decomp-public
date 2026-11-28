#include "types.h"
typedef struct { s16 x, y, z; } V;
typedef struct { s16 a, b; } T;
extern const T gUnitActorFirstDepthCornerXOffset[];
extern const T gUnitActorDepthCornerOffsetTail[];
extern void Map_ProjectWorldPositionVector(V *, V *);
extern s32 Map_GetWorldPositionDepthOffsetThunk(V *);
extern u32 UnitActor_GetUnit(u8 *);
extern BOOL Unit_UsesThreeByThreeFootprint(u32);
typedef struct { u8 pad[0xc8]; u8 f_c8[4]; s16 fcc; s16 fce[2]; V fd2; } O;
void UnitActor_UpdateProjectedPositionAndDepth(O *o, s32 x, s32 y, s32 z, s32 e)
{
    struct { V a; V b; } l;
    u32 i;
    if (x == o->fd2.x && z == o->fd2.z && y == o->fd2.y) return;
    o->fd2.x = x;
    o->fd2.y = y;
    o->fd2.z = z;
    Map_ProjectWorldPositionVector((V *)o->f_c8, &o->fd2);
    if (Unit_UsesThreeByThreeFootprint(UnitActor_GetUnit((u8 *)o)) == 0 || e != 0) {
        s32 k;
        o->fcc = o->fcc + Map_GetWorldPositionDepthOffsetThunk(&o->fd2);
        if (e != 0) k = 1; else k = -3;
        o->fcc = o->fcc + k;
        return;
    }
    l.b.x = o->fd2.x + 0x20;
    l.b.z = o->fd2.z + 0x20;
    l.b.y = o->fd2.y;
    Map_ProjectWorldPositionVector(&l.a, &l.b);
    l.a.z = l.a.z + Map_GetWorldPositionDepthOffsetThunk(&l.b);
    l.a.z = l.a.z - 3;
    o->fcc = l.a.z;
    i = 0;
    goto cond;
body:
    {
        l.b.x = o->fd2.x + gUnitActorFirstDepthCornerXOffset[i].a;
        l.b.z = o->fd2.z + gUnitActorDepthCornerOffsetTail[i].a;
        Map_ProjectWorldPositionVector(&l.a, &l.b);
        l.a.z = l.a.z + Map_GetWorldPositionDepthOffsetThunk(&l.b);
        l.a.z = l.a.z - 3;
        o->fce[i] = l.a.z;
        i++;
    }
cond:
    if (i < 2) goto body;
}
