#include "types.h"
#pragma opt_strength_reduction off
extern s32 MapCursor_GetMode(void);
extern void MapCursor_SetMode(s32 a);
extern void *UnitActorManager_FindActorCoveringTile(void *a, u32 b, u32 c);
extern void *UnitActor_GetUnit(void *a);
extern s32 Battle_GetAbilityTargetResultClass(void *g, s32 a, s32 b, void *c);
extern void UnitActor_SetColor(void *a, s32 b);
typedef struct { u8 pad[0x90c]; struct { u8 pad[0xc]; void (*cb)(s32); } *f90c; } T;
void Battle_DimInvalidAbilityTargetActors(u8 *buf, s32 n, s32 pa, s32 pb, u8 *g)
{
    s32 t;
    s32 i;
    s32 cnt;
    void *p;
    void *q;
    s32 aa, bb;
    volatile s32 irq;
    volatile s32 b;
    volatile s32 a;
    a = pa;
    b = pb;
    t = MapCursor_GetMode();
    irq = t;
    if (t == 1 || irq == 4) {
        MapCursor_SetMode(4);
    } else {
        MapCursor_SetMode(0);
    }
    cnt = 0;
    i = cnt;
    goto cond;
body:
    p = UnitActorManager_FindActorCoveringTile(g + 0x1b8 + 0x9c00, buf[i * 2], buf[i * 2 + 1]);
    if (p == 0) goto next;
    q = UnitActor_GetUnit(p);
    aa = a;
    bb = b;
    if (Battle_GetAbilityTargetResultClass(g, aa, bb, q) == 0) {
        UnitActor_SetColor(p, 0x4210);
    }
    cnt++;
    if (cnt < 3) goto next;
    cnt = 0;
    ((T *)(g + 0xc000))->f90c->cb(1);
next:
    i++;
cond:
    if (i < n) goto body;
    MapCursor_SetMode(irq);
}
